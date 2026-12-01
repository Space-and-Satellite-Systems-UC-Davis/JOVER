#include "stm32g474xx.h"
#include "TestDefinition.h"
#include "watchdog.h"
#include "Timers/systick.h"
#include "GPIO/tests.h"

TestStatus testFunction_Watchdog_Reset() {
	watchdog_iwdg_config(2000);
	systick_init(1000);

	systick_delay_ticks(2100);

	return FAIL;
}

TestStatus testFunction_Watchdog_Stable() {
	watchdog_init(1000);
	systick_init(1000);

	systick_delay_ticks(2100);

	return PASS;
}
