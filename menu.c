
#include "types.h"       // Includes user-defined data types like u8, u16, u32 and s8
#include "lcd.h"         // Includes LCD function declarations
#include "lcd_defines.h" // Includes LCD commands and pin definitions
#include "kpm.h"         // Includes keypad function declarations
#include "delay.h"       // Includes delay function declarations
#include "rtc.h"         // Includes RTC function declarations
#include "menu.h"        // Includes menu function declarations
#include "eint.h"        // Includes external interrupt declarations

/* Default streetlight schedule (hour, minute, second) */
u8 on_h = 18, on_m = 0, on_s = 0;   // Default streetlight ON time is 18:00:00
u8 off_h = 6, off_m = 0, off_s = 0; // Default streetlight OFF time is 06:00:00

/* Display two digit number */
void Print2(u8 n)
{
    CharLCD('0' + n / 10); // Displays the tens digit
    CharLCD('0' + n % 10); // Displays the units digit
}

/* Read one keypad key */
u8 GetKey(void)
{
    u8 key;                  // Stores the pressed keypad key

    key = KeyScan();         // Scans the keypad and returns the pressed key

    while(ColScan() == 0);   // Waits until the key is released
    delay_ms(20);            // Adds a small delay to avoid key bouncing

    return key;              // Returns the pressed key
}

u8 AskValue(s8 *msg, u8 min, u8 max)
{
    u32 num;                 // Stores the number entered through the keypad
    u8 last;                 // Stores the last key pressed

    while(1)                 // Repeats until the user enters a valid value
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD(msg);         // Displays the message passed to this function

        num = 0;              // Initializes the entered number to zero
        ReadNum2(&num, &last); // Reads the number and stores the last pressed key

        if(last == 'C')      // Checks whether the user pressed C
            continue;        // Restarts the loop and asks for the value again

        if(last == '=' && num >= min && num <= max) // Checks whether '=' was pressed and the number is within range
            return (u8)num;  // Converts the number to u8 and returns it

        CmdLCD(CLEAR_LCD);   // Clears the LCD to display an error
        StrLCD("Invalid Value"); // Displays an error message
        delay_ms(1000);      // Waits for one second
    }
}

/* Find days in a month */
u8 DaysInMonth(u8 month, u16 year)
{
    if(month == 2)           // Checks whether the month is February
    {
        if((year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0))) // Checks the leap year condition
            return 29;       // February has 29 days in a leap year

        return 28;           // February has 28 days in a normal year
    }

    if(month == 4 || month == 6 || month == 9 || month == 11) // Checks the months having 30 days
        return 30;           // Returns 30 days

    return 31;               // Returns 31 days for the remaining months
}

/* Show a short message for one second */
void ShowMsg(s8 *msg)
{
    CmdLCD(CLEAR_LCD);       // Clears the LCD
    StrLCD(msg);             // Displays the message passed to this function
    delay_ms(1000);          // Displays the message for one second
}

void Edit_Hour(void)
{
    u8 h, m, s, v;           // h, m and s store current time; v stores the new hour

    v = AskValue("Enter Hour", 0, 23); // Gets the new hour from the user (0 to 23)

    RTC_GetTime(&h, &m, &s); // Reads the current hour, minute and second
    RTC_SetTime(v, m, s);    // Updates the hour while keeping the old minute and second

    ShowMsg("Hour Updated"); // Displays the update confirmation
}

void Edit_Min(void)
{
    u8 h, m, s, v;           // h, m and s store current time; v stores the new minute

    v = AskValue("Enter Minute", 0, 59); // Gets the new minute from the user (0 to 59)

    RTC_GetTime(&h, &m, &s); // Reads the current hour, minute and second
    RTC_SetTime(h, v, s);    // Updates the minute while keeping the old hour and second

    ShowMsg("Minute Updated"); // Displays the update confirmation
}

void Edit_Sec(void)
{
    u8 h, m, s, v;           // h, m and s store current time; v stores the new second

    v = AskValue("Enter Second", 0, 59); // Gets the new second from the user (0 to 59)

    RTC_GetTime(&h, &m, &s); // Reads the current hour, minute and second
    RTC_SetTime(h, m, v);    // Updates the second while keeping the old hour and minute

    ShowMsg("Second Updated"); // Displays the update confirmation
}

/* Time submenu : which part of the time to edit */
void Edit_Time(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the time submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("1.Hour 2.Min"); // Displays the hour and minute options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("3.Sec   C=Back"); // Displays the second and back options

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_Hour(); // Calls the function to edit the hour
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_Min();  // Calls the function to edit the minute
                break;       // Exits the switch

            case '3':        // If the user selects option 3
                Edit_Sec();  // Calls the function to edit the second
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the previous menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* ================= DATE : date / month / year, one at a time ================= */

/* Date of the month (1 to 28/29/30/31 for the current month) */
void Edit_DateNum(void)
{
    u8 d, m, v;              // d stores date, m stores month and v stores the new date
    u16 y;                   // Stores the current year

    RTC_GetDate(&d, &m, &y); // Reads the current date, month and year

    v = AskValue("Enter Date", 1, DaysInMonth(m, y)); // Gets a valid date for the current month

    RTC_SetDate(v, m, y);    // Updates the date while keeping the current month and year

    ShowMsg("Date Updated"); // Displays the update confirmation
}

void Edit_Month(void)
{
    u8 d, m, v;              // d stores date, m stores month and v stores the new month
    u16 y;                   // Stores the current year

    v = AskValue("Enter Month", 1, 12); // Gets the new month from the user (1 to 12)

    RTC_GetDate(&d, &m, &y); // Reads the current date, month and year

    if(d > DaysInMonth(v, y)) // Checks whether the current date is invalid in the new month
        d = DaysInMonth(v, y); // Adjusts the date to the last valid day of the new month

    RTC_SetDate(d, v, y);    // Updates the month and keeps the valid date and year

    ShowMsg("Month Updated"); // Displays the update confirmation
}

void Edit_Year(void)
{
    u8 d, m, v;              // d stores date, m stores month and v stores the last two digits of the year
    u16 y;                   // Stores the complete year

    v = AskValue("Year 00-99", 0, 99); // Gets the last two digits of the year

    RTC_GetDate(&d, &m, &y); // Reads the current date, month and year

    y = 2000 + v;            // Converts the entered value into a year from 2000 to 2099

    if(d > DaysInMonth(m, y)) // Checks whether the current date is invalid in the new year
        d = DaysInMonth(m, y); // Adjusts the date if the new year is not a leap year

    RTC_SetDate(d, m, y);    // Updates the year while keeping a valid date and month

    ShowMsg("Year Updated"); // Displays the update confirmation
}

/* Date submenu : which part of the date to edit */
void Edit_Date(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the date submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("1.Date 2.Month"); // Displays the date and month options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("3.Year  C=Back"); // Displays the year and back options

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_DateNum(); // Calls the function to edit the date
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_Month(); // Calls the function to edit the month
                break;       // Exits the switch

            case '3':        // If the user selects option 3
                Edit_Year(); // Calls the function to edit the year
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the previous menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* Edit weekday */
void Edit_Day(void)
{
    u8 day;                  // Stores the weekday entered by the user

    day = AskValue("Day 0SUN-6SAT", 0, 6); // Gets the weekday number (0 = Sunday, 6 = Saturday)

    RTC_SetDay(day);         // Updates the RTC weekday

    CmdLCD(CLEAR_LCD);       // Clears the LCD
    StrLCD("Day Updated");   // Displays the update confirmation
    delay_ms(1000);          // Waits for one second
}

/* RTC submenu */
void RTC_Menu(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the RTC submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("1.Time 2.Date"); // Displays the time and date options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("3.Day C=Back"); // Displays the day and back options

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_Time(); // Opens the time editing submenu
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_Date(); // Opens the date editing submenu
                break;       // Exits the switch

            case '3':        // If the user selects option 3
                Edit_Day();  // Calls the function to edit the weekday
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the main menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* ===== SCHEDULE : ON time and OFF time, hour / minute / second one at a time ===== */

void Edit_ON_Hour(void)
{
    on_h = AskValue("ON Hour", 0, 23); // Gets and stores the streetlight ON hour

    ShowMsg("ON Hour Saved");  // Displays the save confirmation
}

void Edit_ON_Min(void)
{
    on_m = AskValue("ON Minute", 0, 59); // Gets and stores the streetlight ON minute

    ShowMsg("ON Min Saved");   // Displays the save confirmation
}

void Edit_ON_Sec(void)
{
    on_s = AskValue("ON Second", 0, 59); // Gets and stores the streetlight ON second

    ShowMsg("ON Sec Saved");   // Displays the save confirmation
}

void Edit_OFF_Hour(void)
{
    off_h = AskValue("OFF Hour", 0, 23); // Gets and stores the streetlight OFF hour

    ShowMsg("OFF Hour Saved"); // Displays the save confirmation
}

void Edit_OFF_Min(void)
{
    off_m = AskValue("OFF Minute", 0, 59); // Gets and stores the streetlight OFF minute

    ShowMsg("OFF Min Saved");  // Displays the save confirmation
}

void Edit_OFF_Sec(void)
{
    off_s = AskValue("OFF Second", 0, 59); // Gets and stores the streetlight OFF second

    ShowMsg("OFF Sec Saved");  // Displays the save confirmation
}

/* ON time submenu : which part of the ON time to edit */
void Edit_ON_Time(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the ON time submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("ON:1.Hour 2.Min"); // Displays the ON hour and minute options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("3.Sec   C=Back"); // Displays the second and back options

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_ON_Hour(); // Calls the function to edit the ON hour
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_ON_Min(); // Calls the function to edit the ON minute
                break;       // Exits the switch

            case '3':        // If the user selects option 3
                Edit_ON_Sec(); // Calls the function to edit the ON second
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the schedule menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* OFF time submenu : which part of the OFF time to edit */
void Edit_OFF_Time(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the OFF time submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("OFF:1.Hour 2.Min"); // Displays the OFF hour and minute options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("3.Sec   C=Back"); // Displays the second and back options

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_OFF_Hour(); // Calls the function to edit the OFF hour
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_OFF_Min(); // Calls the function to edit the OFF minute
                break;       // Exits the switch

            case '3':        // If the user selects option 3
                Edit_OFF_Sec(); // Calls the function to edit the OFF second
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the schedule menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* Schedule submenu */
void Schedule_Menu(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the schedule submenu
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        StrLCD("1.ON 2.OFF"); // Displays the ON and OFF schedule options

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("C=Back");     // Displays the back option

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                Edit_ON_Time(); // Opens the ON time editing submenu
                break;       // Exits the switch

            case '2':        // If the user selects option 2
                Edit_OFF_Time(); // Opens the OFF time editing submenu
                break;       // Exits the switch

            case 'C':        // If the user presses C
                return;      // Returns to the main menu

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

/* Display the street light schedule (ON and OFF time with seconds) */
void Show_Settings(void)
{
    CmdLCD(CLEAR_LCD);       // Clears the LCD

    StrLCD("ON  ");          // Displays the ON label
    Print2(on_h);            // Displays the ON hour in two digits
    CharLCD(':');            // Displays a colon separator
    Print2(on_m);            // Displays the ON minute in two digits
    CharLCD(':');            // Displays a colon separator
    Print2(on_s);            // Displays the ON second in two digits

    CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line

    StrLCD("OFF ");           // Displays the OFF label
    Print2(off_h);           // Displays the OFF hour in two digits
    CharLCD(':');            // Displays a colon separator
    Print2(off_m);           // Displays the OFF minute in two digits
    CharLCD(':');            // Displays a colon separator
    Print2(off_s);           // Displays the OFF second in two digits
}

/* Main menu */
void Menu_Run(void)
{
    u8 key;                  // Stores the key pressed by the user

    while(1)                 // Keeps displaying the main menu until the user exits
    {
        CmdLCD(CLEAR_LCD);   // Clears the LCD
        CmdLCD(GOTO_LINE1_POS0); // Moves the cursor to the first LCD line
        StrLCD("1.EDIT RTC"); // Displays the RTC editing option
        CmdLCD(GOTO_LINE1_POS0+11); // Moves the cursor to the position for the exit option
        StrLCD("C=EXT");      // Displays the exit option

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("2.SCHEDULE"); // Displays the schedule editing option

        key = GetKey();      // Reads the user's keypad selection

        switch(key)          // Checks which key was pressed
        {
            case '1':        // If the user selects option 1
                RTC_Menu();  // Opens the RTC submenu
                break;       // Returns to the main menu after RTC submenu exits

            case '2':        // If the user selects option 2
                Schedule_Menu(); // Opens the schedule submenu
                break;       // Returns to the main menu after schedule submenu exits

            case 'C':        // If the user presses C
                menu_flag = 0; // Clears the menu flag to indicate menu exit
                return;      // Exits the main menu function

            default:         // If any other key is pressed
                break;       // Does nothing
        }
    }
}

