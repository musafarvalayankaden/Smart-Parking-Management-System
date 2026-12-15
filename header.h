#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct date
{
int day;
int month;
int year;
}date;
typedef struct time
{
int hour;
int minute;
}time;


typedef struct parking
{
int slot_no;
char vehicle_no[20];
char owner_name[30];
int vehicle_type;
int status;
struct date entry_date;
struct time entry_time;
struct date exit_date;
struct time exit_time;
struct parking *next;
}parking;


void parking_slot();
void vehicle_entry();
void vehicle_exit();
void display_details();
void search_vehicle();
void display_summary();
void exit_program();



