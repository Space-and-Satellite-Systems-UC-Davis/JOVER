

#include "rtc.h"
#include "TestDefinition.h"


TestStatus calendarTest(){
	rtc_config(LSE, 0);

	uint8_t year = 26;
	Month month = 12;
	uint8_t date = 31;
	Week day = 7;
	uint8_t hour = 23;
	uint8_t minute = 59;
	uint8_t second = 55;

	rtc_setCalendar(year, month, date, day);

	rtc_setTime(hour, minute, second);

	uint32_t count = 0;

	//checking if the time has rolled over successfully
	while( count < 10){
		rtc_getTime(&hour, &minute, &second);
		rtc_getCalendar(&year, &month, &date, &day);
		if(hour == 0 && minute == 0 && year == 27 && month == 1 && date == 1 && day == 1){
			return PASS;
		}
		count++;
		// wait one second (about)
		delay_loops(10000000);

	}
	return FAIL;
}
