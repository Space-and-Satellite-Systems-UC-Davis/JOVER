


#include "rtc.h"
#include <stdbool.h>
#include "stm32g474xx.h"
#include "TestDefinition.h"


void delay_loops(uint32_t count){
	while(count--){
		__asm("nop");
	}
}

void backup_domain_controlEnable() {
	PWR->CR1 |= PWR_CR1_DBP;
}

void backup_domain_controlDisable() {
	PWR->CR1 &= ~PWR_CR1_DBP;
}

bool is_not_init_RTC() { return !(RTC->ICSR & RTC_ICSR_INITF); }
void rtc_openWritingPrivilege() {
	// Allow Backup Domain Writing Access
	backup_domain_controlEnable();

	// Enable RTC Write Privilege
	RTC->WPR = RTC_WPR_WRITE_PROTECT_ON_1;
	RTC->WPR = RTC_WPR_WRITE_PROTECT_ON_2;

	// Enter RTC Initialization mode, wait for confirmation of initialization mode
	RTC->ICSR |= RTC_ICSR_INIT;
	while(is_not_init_RTC()){}
	//wait_with_timeout(is_not_init_RTC, DEFAULT_TIMEOUT_MS); implement timeout yay
}

void rtc_closeWritingPrivilege() {
	// Exit Initialization Mode
	RTC->ICSR &= ~RTC_ICSR_INIT;

	// Enable RTC Write Protection
	RTC->WPR = RTC_WPR_WRITE_PROTECT_OFF;

	// Close Backup Domain Writing Access
	backup_domain_controlDisable();
}

uint32_t getUnixTime(uint32_t d_seconds, uint32_t d_minutes, uint32_t d_hours);

/***************************** RTC CONFIGURATIONS ****************************/

bool is_BDRST_not_set() { return (RCC->BDCR & RCC_BDCR_BDRST) == 0; }
bool is_LSE_not_ready() { return !(RCC->BDCR & RCC_BDCR_LSERDY); }
void rtc_config(Oscillator clock_source, int forced_config){

	// do nothing if the clock is already configured
	if ((RTC->ICSR & RTC_ICSR_INITS) && !forced_config) {
			return;
	}

	backup_domain_controlEnable();

	// reset the clock
	RCC->BDCR |= RCC_BDCR_BDRST;
	//wait_with_timeout(is_BDRST_not_set, DEFAULT_TIMEOUT_MS); to be implemented
	while(is_BDRST_not_set()){

	}
	RCC->BDCR &= ~RCC_BDCR_BDRST;

	//select the RTC clock source
	switch(clock_source){
	case 0: 	//LSI
		RCC->BDCR |= RCC_BDCR_RTCSEL_0;
		break;
	case 1: 	//LSE
		RCC->BDCR |= RCC_BDCR_RTCSEL_1;
		RCC->BDCR |= RCC_BDCR_LSEON;
		break;
	/*case 2: //HSE
		RCC->BDCR |= RCC_BDCR_RTCSEL_Msk;
		break; */
	}

	if ((RCC->BDCR & RCC_BDCR_LSEON) != 0) {
			// wait for the LSE Oscillator to stabilize
			delay_loops(5000000);
			//wait_with_timeout(is_LSE_not_ready, DEFAULT_TIMEOUT_MS); to be implemented
			while(is_LSE_not_ready()){

			}

		}

	// Enable the RTC Clock
	RCC->BDCR |= RCC_BDCR_RTCEN;

	backup_domain_controlDisable();

	rtc_openWritingPrivilege();

	// Select the RTC clock source
	switch (clock_source) {
		case 0:
			RTC->PRER =
			(127 << RTC_PRER_PREDIV_A_Pos) | (255 << RTC_PRER_PREDIV_S_Pos);
			break;
		case 1:
			RTC->PRER =
			(127 << RTC_PRER_PREDIV_A_Pos) | (249 << RTC_PRER_PREDIV_S_Pos);
			break;
		/*case 2: //HSE
				break; */
		}

	// Bypass the Shadow registers to read RTC directly
	RTC->CR |= RTC_CR_BYPSHAD;

	rtc_closeWritingPrivilege();
}


/****************************** RTC TIME SETTERS *****************************/
void rtc_setCalendar(uint8_t year, Month month, uint8_t date, Week day) {
	// check to make sure all inputs are valid
		if (year == 0 || year > 99) {
			return;
		}
		if ((month < January) || (month > December)) {
			return;
		}
		if ((date == 0) || (date > 31)) {
			return;
		}
		if ((day < Monday) || (day > Sunday)) {
			return;
		}

		rtc_openWritingPrivilege();

		// reset all the values
		RTC->DR &= ~(
			  RTC_DR_YT_Msk		// Year Tens Digit
			| RTC_DR_YU_Msk		// Year Ones Digit
			| RTC_DR_WDU_Msk	// Weekday Digit
			| RTC_DR_MT_Msk		// Month Tens Digit
			| RTC_DR_MU_Msk		// Month Ones Digit
			| RTC_DR_DT_Msk		// Date Tens Digit
			| RTC_DR_DU_Msk		// Date Ones Digit
			);

		// set the new values
		RTC->DR |= (
			  (year / 10)  << RTC_DR_YT_Pos		// Year Tens Digit
			| (year % 10)  << RTC_DR_YU_Pos		// Year Ones Digit
			| (day)        << RTC_DR_WDU_Pos	// Weekday encoding
			| (month / 10) << RTC_DR_MT_Pos		// Month Tens Digit
			| (month % 10) << RTC_DR_MU_Pos		// Month Ones Digit
			| (date / 10)  << RTC_DR_DT_Pos		// Date Tens Digit
			| (date % 10)  << RTC_DR_DU_Pos		// Date Ones Digit
			);

		rtc_closeWritingPrivilege();
}

void rtc_setTime(uint8_t hour, uint8_t minute, uint8_t second){
	rtc_openWritingPrivilege();

	// reset all the values
	RTC->TR &= ~(
		  RTC_TR_HT_Msk		// Hour Tens Digit
		| RTC_TR_HU_Msk		// Hour Ones Digit
		| RTC_TR_MNT_Msk	// Minute Tens Digit
		| RTC_TR_MNU_Msk	// Minute Tens Digit
		| RTC_TR_ST_Msk		// Second Tens Digit
		| RTC_TR_SU_Msk		// Second Ones Digit
	);

	// set the new values
	RTC->TR |= (
		  (hour / 10)   << RTC_TR_HT_Pos	// Hour Tens Digit
		| (hour % 10)   << RTC_TR_HU_Pos	// Hour Ones Digit
		| (minute / 10) << RTC_TR_MNT_Pos	// Minute Tens Digit
		| (minute % 10) << RTC_TR_MNU_Pos	// Minute Tens Digit
		| (second / 10) << RTC_TR_ST_Pos	// Second Tens Digit
		| (second % 10) << RTC_TR_SU_Pos	// Second Ones Digit
	);

	rtc_closeWritingPrivilege();
}

/****************************** RTC TIME GETTERS *****************************/

void rtc_getTime(uint8_t *hour, uint8_t *minute, uint8_t *second) {
	// Time register
	uint32_t tr_reg = 0;

	// If shadow registers are bypassed
	if (RTC->CR & RTC_CR_BYPSHAD) {
		// If bypassing, read twice to ensure consistent registers
		uint32_t tr_check = 0;
		uint32_t retries = 0;
		const uint32_t max_retries = 10000;

		do {
			tr_reg = RTC->TR;
			tr_check = RTC->TR;
			retries++;
		} while ((tr_reg != tr_check) && (retries < max_retries));

	} else {
		// Shadow mode, do single read
		tr_reg = RTC->TR;
	}

	// Converting BCD to binary
	// Hour
	uint8_t ht = (tr_reg & RTC_TR_HT_Msk) >> RTC_TR_HT_Pos;
	uint8_t hu = (tr_reg & RTC_TR_HU_Msk) >> RTC_TR_HU_Pos;
	*hour = (ht * 10) + hu;
	// Minute
	uint8_t mnt = (tr_reg & RTC_TR_MNT_Msk) >> RTC_TR_MNT_Pos;
	uint8_t mnu = (tr_reg & RTC_TR_MNU_Msk) >> RTC_TR_MNU_Pos;
	*minute = (mnt * 10) + mnu;
	// Second
	uint8_t st = (tr_reg & RTC_TR_ST_Msk) >> RTC_TR_ST_Pos;
	uint8_t su = (tr_reg & RTC_TR_SU_Msk) >> RTC_TR_SU_Pos;
	*second = (st * 10) + su;

}

void rtc_getCalendar(uint8_t *year, Month *month, uint8_t *date, Week *day){
	// Date register
		uint32_t dr_reg = 0;

		// If shadow registers are bypassed
		if (RTC->CR & RTC_CR_BYPSHAD) {
			// If bypassing, read twice to ensure consistent registers
			uint32_t dr_check = 0;

			// Retry max amount of times
			// Can maybe swap for is_time_out()
			uint32_t retries = 0;
			const uint32_t max_retries = 10000;

			do {
				dr_reg = RTC->DR;
				dr_check = RTC->DR;
				retries++;
			} while ((dr_reg != dr_check) && (retries < max_retries));

		} else {
			// else in shadow mode, the shadow registers are frozen during read
			// so single 32-bit read captures the consistent state
			dr_reg = RTC->DR;
		}

		// Converting BCD to binary
		// Year
		uint8_t yt = (dr_reg & RTC_DR_YT_Msk) >> RTC_DR_YT_Pos;
		uint8_t yu = (dr_reg & RTC_DR_YU_Msk) >> RTC_DR_YU_Pos;
		*year = (yt * 10) + yu;
		// Month
		uint8_t mt = (dr_reg & RTC_DR_MT_Msk) >> RTC_DR_MT_Pos;
		uint8_t mu = (dr_reg & RTC_DR_MU_Msk) >> RTC_DR_MU_Pos;
		*month = (mt * 10) + mu;
		// Date
		uint8_t dt = (dr_reg & RTC_DR_DT_Msk) >> RTC_DR_DT_Pos;
		uint8_t du = (dr_reg & RTC_DR_DU_Msk) >> RTC_DR_DU_Pos;
		*date = (dt * 10) + du;

		// Day of week (1 = Monday through 7 = Sunday)
		*day = (dr_reg & RTC_DR_WDU_Msk) >> RTC_DR_WDU_Pos;
}

uint32_t rtc_getUnixTime(void){
	uint8_t h, m, s;
	rtc_getTime(&h, &m, &s);
	return getUnixTime(s,m,h);
}




uint32_t getUnixTime(
		uint32_t d_seconds,
		uint32_t d_minutes,
		uint32_t d_hours
) {
    uint32_t unix_time = 0;
    unix_time += d_seconds;
    unix_time += d_minutes * 60;
    unix_time += d_hours * 60 * 60;

    return unix_time;
}
