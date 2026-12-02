#ifndef PWM_AUDIO_H
#define PWM_AUDIO_H

#include <stdbool.h>

void pwm_audio_init(void);
bool pwm_audio_play(void);
void pwm_audio_stop(void);

#endif