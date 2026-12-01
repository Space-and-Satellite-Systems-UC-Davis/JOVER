#include "watchdog.h"

void get_prescale_and_reload_Watchdog(int* pr, int* reload_value, int ms, int clock_speed_khz, int prescale_resolution) {
	// Calculate the number of cycles in the time prescribed
	int cycles = (ms) * clock_speed_khz;

	int temp_cycles = cycles;
	*pr = 0;
	int divider = 2;
	while (temp_cycles > 1) {
		(*pr)++;
		temp_cycles /= 2;
		divider *= 2;
	}

	int max_divider = 1;
	for (int i = 0; i < prescale_resolution; i++) {
		max_divider *= 2;
	}

	*pr = (*pr) > prescale_resolution - 1 ? prescale_resolution - 1  : *pr;
	divider = divider > max_divider ? max_divider : divider;

	*reload_value = cycles / divider;
}

void watchdog_init(int ms) {
	if (ms > IWDG_MAX_TIMEOUT || ms < 15) {
		return;
	}

	watchdog_iwdg_config(ms);
	watchdog_interrupt_config(ms - 10);
}

void watchdog_interrupt_config(int ms) {
	IWDG->KR = IWDG_START;
	IWDG->KR = IWDG_ENABLE;

	// The power of two the prescale of the Watchdog counter will be
	int pr;

	// The Reload value for the Watchdog counter
	int RLR;
	get_prescale_and_reload_Watchdog(&pr, &RLR, ms, LSI_FREQ, 8);

	IWDG->PR = pr;

	IWDG->RLR = RLR;

	IWDG->KR = IWDG_KICK;

	RCC->APB1ENR1 |= (1 << 1);
	WATCHDOG_TIMER->DIER |= 1;
	WATCHDOG_TIMER->CR1 &= ~(1);
	WATCHDOG_TIMER->CR1 |= (0b101 << 2);

	int PSC, ARR = 1;

	int cycles = (ms) * APB1_FREQ;
	PSC = cycles >= 65535 ? 65535 : cycles;
	ARR = cycles / PSC;

	WATCHDOG_TIMER->PSC = PSC;

	WATCHDOG_TIMER->ARR = ARR;

	NVIC_EnableIRQ(TIM3_IRQn);

	WATCHDOG_TIMER->CR1 |= 1;
}

void TIM3_IRQHandler() {
	if (WATCHDOG_TIMER->SR) {
		WATCHDOG_TIMER->SR = 0;
		IWDG->KR = IWDG_KICK; // Kick the dog :(
	}
}

void watchdog_iwdg_config(int ms) {
	if (ms > 32768) {
		return;
	}

	IWDG->KR = IWDG_START;
	IWDG->KR = IWDG_ENABLE;

	// The power of two the prescale of the Watchdog counter will be
	int pr;

	// The Reload value for the Watchdog counter
	int RLR;
	get_prescale_and_reload_Watchdog(&pr, &RLR, ms, LSI_FREQ, 8);

	IWDG->PR = pr;

	IWDG->RLR = RLR;

	IWDG->KR = IWDG_KICK; // Kick the dog :(
}
