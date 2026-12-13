
#ifndef MENU_H                 // Checks whether MENU_H is not already defined
#define MENU_H                 // Defines MENU_H to prevent multiple inclusion

#include "types.h"             // Includes user-defined data types like u8

extern u8 on_h, on_m, off_h, off_m; // Declares schedule variables defined in menu.c

void Print2(u8 n);              // Displays a number using two digits
void Menu_Run(void);            // Executes the main menu
void Show_Settings(void);       // Displays the streetlight ON and OFF schedule

void RTC_Menu(void);            // Displays the RTC submenu
void Schedule_Menu(void);       // Displays the streetlight schedule submenu

void Edit_Time(void);           // Allows the user to edit time
void Edit_Date(void);           // Allows the user to edit date
void Edit_Day(void);            // Allows the user to edit weekday

void Edit_ON_Time(void);        // Allows the user to edit streetlight ON time
void Edit_OFF_Time(void);       // Allows the user to edit streetlight OFF time

#endif                          // Ends the MENU_H header guard



