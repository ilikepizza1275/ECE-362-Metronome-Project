#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/irq.h"
#include "hardware/pwm.h"
#include "hardware/sync.h"
#include "audio.h"
#include "pwm_audio.h"

// GP36 carries the PWM signal to the filter and amplifier.
#define AUDIO_PWM_GPIO 36

// The counter runs from 0 through 2047, giving 2048 counts.
// With a 150 MHz clock and divider of 1, the carrier is
// approximately 73.24 kHz.
#define AUDIO_PWM_TOP 2047
#define AUDIO_PWM_PERIOD (AUDIO_PWM_TOP + 1)

// Silence is 50% duty, or 1024 of the 2048 counts.
// The input coupling capacitor removes this signal's DC bias.
#define AUDIO_PWM_IDLE (AUDIO_PWM_PERIOD / 2)

// Store the PWM hardware identifiers for GP36.
static uint audio_slice;
static uint audio_channel;

// Store the actual system clock frequency for sample timing.
static uint32_t system_clock_hz;

// Prevent playback calls before the PWM hardware is configured.
static bool initialized = false;

// Point to the existing audio buffer owned by audio.c.
// This pointer lets playback use the samples without copying them.
static const uint8_t *sample_buffer;

// Number of samples available and index of the next sample.
static uint32_t sample_count;
static uint32_t sample_index;

// These values determine when to output the next audio sample.
// Each PWM wrap adds sample_rate * PWM_PERIOD to sample_phase.
// Reaching system_clock_hz means one sample interval has elapsed.
// Keeping the remainder avoids rounding every sample interval.
static uint32_t sample_phase;
static uint32_t sample_phase_step;

// The interrupt reads this flag, while foreground code changes it.
// Playback state updates are protected by disabling interrupts.
static volatile bool playing = false;

// Runs whenever the PWM counter wraps back to zero.
// Keep SD-card reads and printf calls outside this interrupt.
static void pwm_audio_handler(void) {
    // Acknowledge this slice's interrupt.
    pwm_clear_irq(audio_slice);

    // Leave the PWM duty unchanged while playback is inactive.
    if (!playing) {
        return;
    }

    // Advance the timing accumulator by one PWM period.
    sample_phase += sample_phase_step;

    // Hold the current sample until the next sample is due.
    if (sample_phase < system_clock_hz) {
        return;
    }

    // Preserve the timing remainder for the following sample.
    sample_phase -= system_clock_hz;

    // After the last sample has played for its interval,
    // return to silence and mark playback as finished.
    if (sample_index >= sample_count) {
        pwm_set_chan_level(
            audio_slice, audio_channel, AUDIO_PWM_IDLE);

        playing = false;
        return;
    }

    // The WAV loader supplies unsigned 8-bit PCM:
    //   0   = most negative amplitude
    //   128 = silence
    //   255 = most positive amplitude
    //
    // Multiplying by 8 maps samples into the PWM counter range:
    //   0   -> 0
    //   128 -> 1024, or 50% duty
    //   255 -> 2040

    // Center the unsigned sample around zero.
    int32_t sample =
    (int32_t)sample_buffer[sample_index] - 128;

    // Map unsigned 8-bit samples into the PWM range.
// The external resistor divider reduces the amplifier input.
uint16_t level =
    (uint16_t)sample_buffer[sample_index] *
    (AUDIO_PWM_PERIOD / 256);
    // Move forward so the next update uses the next sample.
    sample_index++;

    // Schedule the new duty cycle.
    // PWM hardware applies it at the next counter wrap.
    pwm_set_chan_level(audio_slice, audio_channel, level);
}

// Call once during startup, before requesting playback.
void pwm_audio_init(void) {
    // Connect GP36 to its PWM peripheral.
    gpio_set_function(AUDIO_PWM_GPIO, GPIO_FUNC_PWM);

    // Find the slice and channel assigned to GP36.
    audio_slice = pwm_gpio_to_slice_num(AUDIO_PWM_GPIO);
    audio_channel = pwm_gpio_to_channel(AUDIO_PWM_GPIO);

    // Read the clock frequency instead of assuming 150 MHz.
    system_clock_hz = clock_get_hz(clk_sys);

    // Use the default count-up mode with no clock division.
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 1.0f);
    pwm_config_set_wrap(&config, AUDIO_PWM_TOP);

    // Configure the counter while it is stopped.
    pwm_init(audio_slice, &config, false);

    // Set silence before starting the PWM.
    pwm_set_chan_level(
        audio_slice, audio_channel, AUDIO_PWM_IDLE);

    // Clear any pending interrupt and install our handler.
    // This handler owns PWM_IRQ_WRAP_0 in this implementation.
    pwm_clear_irq(audio_slice);
    irq_set_exclusive_handler(
        PWM_IRQ_WRAP_0, pwm_audio_handler);

    // Enable wrap interrupts for this slice and at the CPU.
    pwm_set_irq0_enabled(audio_slice, true);
    irq_set_enabled(PWM_IRQ_WRAP_0, true);

    // Allow playback requests, then start the PWM counter.
    initialized = true;
    pwm_set_enabled(audio_slice, true);
}

// Start or restart the WAV currently loaded into RAM.
// Returns false if initialization or audio data is missing,
// or if the sample rate exceeds the PWM carrier frequency.
bool pwm_audio_play(void) {
    if (!initialized) {
        return false;
    }

    // Read the buffer information through audio.c's getters.
    const uint8_t *buffer = audio_get_buffer();
    uint32_t length = audio_get_length();
    uint32_t rate = audio_get_sample_rate();

    // Calculate in 64 bits so a large rate cannot overflow
    // before we validate it.
    uint64_t phase_step =
        (uint64_t)rate * AUDIO_PWM_PERIOD;

    // This implementation outputs at most one new sample
    // per PWM wrap, so the sample rate must fit that limit.
    if (length == 0 || rate == 0 ||
        phase_step > system_clock_hz) {
        return false;
    }

    // Temporarily disable interrupts on this core so the
    // handler cannot see a partially updated playback state.
    uint32_t interrupt_state = save_and_disable_interrupts();

    sample_buffer = buffer;
    sample_count = length;
    sample_index = 0;
    sample_phase_step = (uint32_t)phase_step;

    // Arrange for the first sample to become due on the
    // next PWM interrupt, then mark playback as active.
    sample_phase = system_clock_hz - sample_phase_step;
    playing = true;

    // Restore the interrupt state that existed on entry.
    restore_interrupts(interrupt_state);
    return true;
}

// Stop playback before loading another WAV into the same buffer.
// Call playback control and audio loading from the same core.
void pwm_audio_stop(void) {
    if (!initialized) {
        return;
    }

    // Protect the playback flag and output update together.
    uint32_t interrupt_state = save_and_disable_interrupts();

    playing = false;

    // Keep the PWM running at its silence level.
    pwm_set_chan_level(
        audio_slice, audio_channel, AUDIO_PWM_IDLE);

    restore_interrupts(interrupt_state);
}