
#ifndef RTC_H                         // Checks whether RTC_H is already defined.
#define RTC_H                         // Defines RTC_H to prevent multiple inclusion.

#include "types.h"                    // Includes user-defined data types.

/* RTC initialization function */
void RTC_Init(void);                   // Initializes RTC and validates default time and date.

/* RTC time setting function */
void RTC_SetTime(u8 h, u8 m, u8 s);    // Sets hours, minutes and seconds.

/* RTC date setting function */
void RTC_SetDate(u8 d, u8 m, u16 y);  // Sets date, month and year.

/* RTC day setting function */
void RTC_SetDay(u8 day);              // Sets day of the week.

/* RTC time reading function */
void RTC_GetTime(u8 *h, u8 *m, u8 *s); // Reads hours, minutes and seconds.

/* RTC date reading function */
void RTC_GetDate(u8 *d, u8 *m, u16 *y); // Reads date, month and year.

/* RTC day reading function */
u8 RTC_GetDay(void);                  // Returns the current day of the week.

#endif                                // Ends RTC_H include guard.




