# Coverage: chapter 20

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 211 | Recap: TIM4 blinked DS1 | kept | Opening |
| 211 | Goal: TIM3 channel 2 controls DS0 | kept | Opening |
| 212 | What PWM is | kept | The trick is to be fast |
| 212 | Where PWM is used | kept | The trick is to be fast |
| 212 | A pin only gives 3.3 V or 0 V | kept | Opening |
| 212 | PWM can stand for a voltage in between, such as 1.5 V (sine wave figure) | moved | 32: that chapter builds a real voltage this way |
| 213 | TIM6 and TIM7 cannot do PWM, the other timers can | kept | Let the timer do the flicking |
| 213 | Four outputs per general-purpose timer, up to seven on TIM1 and TIM8 | kept | Let the timer do the flicking |
| 213 | ARR sets the frequency, CCR sets the duty cycle | kept | Let the timer do the flicking |
| 213 | Eight compare modes exist | dropped | Only PWM modes 1 and 2 matter here |
| 213 | PWM mode 1 and mode 2 | kept | Writing the program |
| 213-214 | Edge-aligned mode, counting up | kept | Figure fig-pwm |
| 214 | CCR at 0 is always inactive, above ARR is always active | kept | Text after fig-pwm |
| 214 | Edge-aligned mode, counting down | dropped | Our program only counts up |
| 214-215 | Center-aligned modes 1, 2, and 3 | dropped | Not needed here, and the chapter says so |
| 216 | Turn on the TIM3, GPIOB, and AFIO clocks | kept | Writing the program |
| 216 | Remap table for TIM3 channel 2 | kept | Figure fig-remap |
| 217 | PB5 as alternate function push-pull | kept | Writing the program |
| 216-219 | ST library functions and structures for PWM | pending | The library version of the program is not written yet |
| 218 | Output polarity | kept | Writing the program |
| 218 | Start the timer | kept | start_pwm code |
| 218 | Change CCR2 to change the brightness | kept | Writing the program |
| 219 | Preload for CCR and ARR | kept | Writing the program |
| 219 | TIM1 and TIM8 need the MOE bit | kept | Try it on the board |
| 219 | DS0 is on PB5 | kept | Getting the signal to DS0 |
| 220-221 | The PWM setup code | kept | start_pwm code |
| 221 | All general-purpose channels work the same way | kept | Try it on the board |
| 222 | How to get 2 kHz | kept | Writing the program |
| 222 | You can change the frequency, but watch for flicker | kept | Corrected in: What we changed |
| 222-223 | Brightness barely changes above a duty of 300 | kept | Why not just count up evenly? |
| 223 | Expected result | kept | Try it on the board |
| 223 | Homework: buzzer volume with TIM4 channel 3 | kept | Your turn |
| 211, 213, 215, 216 | Where to read more in the reference manual: timers, GPIO and AFIO remapping | kept | Try it on the board |
| 212 | PWM is simple, flexible, and quick to respond | kept | Said through the examples in The trick is to be fast |
| 212 | With enough bandwidth, PWM can encode any analog value | moved | 32: that chapter turns PWM into a real voltage |
| 213 | Duty cycle is high time divided by the period | kept | The trick is to be fast, with a note about our active-low LED |
| 218 | Complementary output and idle state fields are only for the advanced timers | dropped | We only use TIM3 |
| 221 | The CCR2 preload is needed, the ARR preload is optional | kept | Writing the program |
| 222-223 | CCR2 must not go above 499 | kept | Corrected in: What we changed |
