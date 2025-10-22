#ifndef SCHEDULE_H
#define SCHEDULE_H

// Day names
typedef enum {
    MON, TUE, WED, THU, FRI, SAT, SUN, NUM_DAYS
} Day;

// Time: hour and minute
typedef struct {
    int hour;
    int minute;
} Time;

// TimeSlot: one block of available time
typedef struct TimeSlot {
    Day day;
    Time start;
    Time end;
    int num_people;  // how many people available
    struct TimeSlot* next;
} TimeSlot;

// Schedule: collection of time slots
typedef struct {
    TimeSlot* slots;
    int total_slots;
} Schedule;

// Given on plink, schedule.h, functions to complete
// Read availability from a text file and populate a Schedule data structure
int read_schedule_from_file(const char* filename, Schedule* person);

// Find common available time slots across multiple schedules and return a common Schedule
Schedule* find_common_availability(Schedule* people_schedules, int num_people);

// Rank time slots based on number of people available and provide ranked time slots
int rank_time_slots(Schedule* people, int num_people, Schedule* ranked_slots);

// Output results to a file
void write_availability_to_file(const char* filename, Schedule* slots);

// Pretty print availability in a table format
void print_availability_table(Schedule* slots);

// my helper functions
void free_schedule(Schedule* schedule);
Time make_time(int hour, int minute);
int time_to_minutes(Time t);
const char* day_name(Day d);

#endif
