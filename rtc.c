

#include <LPC21xx.h>       // Includes LPC2148 RTC register definitions.
#include "types.h"         // Includes user-defined data types.
#include "rtc.h"           // Includes RTC function declarations.

/* Function to calculate the number of days in a month. */
static u8 DaysIn(u8 month, u16 year)
{
    if(month == 2)                                      // Checks whether the month is February.
    {
        if((year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0))) // Checks leap year condition.
            return 29;                                  // February has 29 days in a leap year.

        return 28;                                      // February has 28 days in a normal year.
    }

    if(month == 4 || month == 6 || month == 9 || month == 11) // Checks months having 30 days.
        return 30;                                      // Returns 30 days.

    return 31;                                          // Returns 31 days for remaining months.
}

/* Function to initialize RTC. */
void RTC_Init(void)
{
    u8 h, m, s, d, mo;                                  // Variables to store time and date.
    u16 y;                                              // Variable to store year.

    CCR = 0x02;                                         // Resets the RTC clock tick counter.
    PREINT  = 456;                                      // Loads integer part of RTC prescaler value.
    PREFRAC = 25024;                                    // Loads fractional part of RTC prescaler value.
    CCR = 0x01;                                         // Enables RTC operation.

    RTC_GetTime(&h, &m, &s);                            // Reads current hours, minutes and seconds.

    if(h > 23 || m > 59 || s > 59)                     // Checks whether time values are invalid.
        RTC_SetTime(16, 0, 0);                          // Sets default time to 16:00:00.

    RTC_GetDate(&d, &mo, &y);                           // Reads current day, month and year.

    if(mo < 1 || mo > 12 || y < 2000 || y > 2099 || d < 1 || d > DaysIn(mo, y)) // Checks date validity.
        RTC_SetDate(12, 11, 2026);                      // Sets default date to 12-11-2026.

    if(RTC_GetDay() > 6)                                // Checks whether day value is invalid.
        RTC_SetDay(4);                                  // Sets default day to Thursday (4).
}

/* Function to set RTC time. */
void RTC_SetTime(u8 h, u8 m, u8 s)
{
    CCR = 0x00;                                         // Disables RTC clock before updating registers.

    HOUR = h;                                           // Loads hours into HOUR register.
    MIN  = m;                                           // Loads minutes into MIN register.
    SEC  = s;                                           // Loads seconds into SEC register.

    CCR = 0x01;                                         // Enables RTC clock after updating time.
}

/* Function to set RTC date. */
void RTC_SetDate(u8 d, u8 m, u16 y)
{
    CCR = 0x00;                                         // Disables RTC clock before updating date.

    DOM   = d;                                          // Loads date into DOM register.
    MONTH = m;                                          // Loads month into MONTH register.
    YEAR  = y;                                          // Loads year into YEAR register.

    CCR = 0x01;                                         // Enables RTC clock after updating date.
}

/* Function to set day of the week. */
void RTC_SetDay(u8 day)
{
    CCR = 0x00;                                         // Disables RTC clock before updating day.

    DOW = day;                                          // Loads day value into DOW register.

    CCR = 0x01;                                         // Enables RTC clock after updating day.
}

/* Function to read current time using CTIME0 register. */
void RTC_GetTime(u8 *h, u8 *m, u8 *s)
{
    u32 t;                                              // Temporary variable to store CTIME0 value.

    t = CTIME0;                                         // Reads combined hours, minutes, seconds and day.

    *s = t & 0x3F;                                      // Extracts seconds from bits 0-5.
    *m = (t >> 8) & 0x3F;                               // Extracts minutes from bits 8-13.
    *h = (t >> 16) & 0x1F;                              // Extracts hours from bits 16-20.
}

/* Function to read current date using CTIME1 register. */
void RTC_GetDate(u8 *d, u8 *m, u16 *y)
{
    u32 t;                                              // Temporary variable to store CTIME1 value.

    t = CTIME1;                                         // Reads combined date, month and year.

    *d = t & 0x1F;                                      // Extracts date from bits 0-4.
    *m = (t >> 8) & 0x0F;                               // Extracts month from bits 8-11.
    *y = (t >> 16) & 0x0FFF;                            // Extracts year from bits 16-27.
}

/* Function to read current day of the week. */
u8 RTC_GetDay(void)
{
    return (CTIME0 >> 24) & 0x07;                       // Extracts day of the week from bits 24-26.
}
