


#include <stdint.h>
#include <stdlib.h>

/**
 * @brief delays for *count* amount of time (10^7 is about 1 second)
 */
void delay_loops(uint32_t count);

/***************************** RTC CONFIGURATIONS ****************************/

/** @cond */
/**
 * Functions to interface with the STM32L476ZG's Internal RTC
 *
 */
/** @endcond */

/**
 * @brief Available RTC oscillators (LSE, LSI, HSE)
 */
typedef enum Oscillator{
	/** @cond */
	LSI,
	LSE,
	//HSE If you really want to use this feel free to implement it yourself
	/** @endcond */
} Oscillator;



/**
 * @brief Months of the year from 1-12 (January-December)
 */
typedef enum Month{
	/** @cond */
	January = 1,
	February,
	March,
	April,
	May,
	June,
	July,
	August,
	September,
	October,
	November,
	December
	/** @endcond */
} Month;

/**
 * @brief Days of the week from 1-7 (Monday-Sunday)
 */
typedef enum Week{
	/** @cond */
	FORBIDDEN,
	Monday,
	Tuesday,
	Wednesday,
	Thursday,
	Friday,
	Saturday,
	Sunday
	/** @endcond */
} Week;

/** @cond */
#define RTC_WPR_WRITE_PROTECT_ON_1 0xCA // RTC_WPR_WRITE_ON_1 and RTC_WPR_WRITE_ON_2 must be used together in the order they are presented
#define RTC_WPR_WRITE_PROTECT_ON_2 0x53 // RTC_WPR_WRITE_ON_1 and RTC_WPR_WRITE_ON_2 must be used together in the order they are presented
#define RTC_WPR_WRITE_PROTECT_OFF 0xFF
/** @endcond */

/**
 * @brief Enumerates all possible RCC_BDCR_RTCSEL options
 */
typedef enum RTCSEL {
	/** @cond */
	RTCSEL_NONE,
	RTCSEL_LSE,
	RTCSEL_LSI,
	RTCSEL_HSE
	/** @endcond */
} RTCSEL;


/**
 * @brief Enumerates all possible RTC_CR_WUCKSEL options
 */
typedef enum WUCKSEL {
	/** @cond */
	WUCKSEL_RTC_DIV16,
	WUCKSEL_RTC_DIV8,
	WUCKSEL_RTC_DIV4,
	WUCKSEL_RTC_DIV2,
	WUCKSEL_ck_spre,
	WUCKSEL_ck_spre_EXTENDED_WUT,
	/** @endcond */

} WUCKSEL;

/**
 * Enables the RTC's Clock. Sets the appropriate pre-scalers
 * based on the oscillator source of the RTC.
 * NOTE : The selected Oscillator must be turned on beforehand.
 * WARNING: Backup Domain excluding RTC_BDCR will be reset
 * WARNING: LSI may deviate by 3+%. Not good real time source.
 *
 * @param  clock_source   options are LSE, LSI, and HSE (but it's best to just use LSE)
 * @param  forced_config  Setting this to 'false' results in the configuration not taking place in case the RTC is pre-initialized
 *
 * @returns None
 */
void rtc_config(Oscillator clock_source, int forced_config);

enum BKPDesignations {
  BootCounter = 0,
  ADCSVars = 1,
};

/****************************** RTC TIME SETTERS *****************************/

/**
 * Sets the Year, Month, Date, and Day in the RTC
 * NOTE : rtc.h provides a few definitions to use for 'month' and 'day'
 * NOTE : 'year' refers only to the tens and ones digits, so 23 in 2023
 *
 * @param year   The tens and ones digits of year to be set.
 * @param month  The month to be set. Use Month enum from rtc.h
 * @param date   The date to be set.
 * @param day    The day to be set. Use Week enum from rtc.h
 *
 * @returns Sets the arguments to current date
 */
void rtc_setCalendar(uint8_t year, Month month, uint8_t date, Week day);

/**
 * Sets a Time on the RTC
 *
 * @param hour    The hour to be set
 * @param minute  The minute to be set
 * @param second  The second to be set
 *
 * @returns Sets the arguments to current time
 */
void rtc_setTime(uint8_t hour, uint8_t minute, uint8_t second);

/****************************** RTC TIME GETTERS *****************************/

/**
 * Returns the current RTC Time.
 * NOTE : The return values are stored in the function arguments
 *
 * @param hour    Where the function stores the current hour value
 * @param minute  Where the function stores the current minute value
 * @param second  Where the function stores the current second value
 *
 * @returns None
 */
void rtc_getTime(uint8_t *hour, uint8_t *minute, uint8_t *second);

/**
 * Returns the current RTC Date (YY, MM, DD, DOW).
 * NOTE : To ensure consistency between time and date, read time first to lock the shadow registers, then read calendar
 *
 * @param year   Where the function stores the year (0 - 99, e.g. 2000 - 2099)
 * @param month  Where the function stores the month (1 - 12, i.e. January - December)
 * @param date   Where the function stores the date (1 - 31)
 * @param day    Where the function stores the weekday (1 - 7, i.e. Monday - Sunday)
 *
 * @returns None
 */
void rtc_getCalendar(uint8_t *year, Month *month, uint8_t *date, Week *day);

/**
 * @brief Returns the current unix time
 *
 * @return uint32_t The unix time
 */
uint32_t rtc_getUnixTime(void);
