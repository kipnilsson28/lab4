#include "schedule.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

//Helper functions (listed in schedule.h) 

// Convert time to minutes: easier for comparisons
int time_to_minutes(Time t) {
    return t.hour * 60 + t.minute;
}

// Make a Time struct
Time make_time(int hour, int minute) {
    Time t;
    t.hour = hour;
    t.minute = minute;
    return t;
}

// Get day name as string
const char* day_name(Day d) {
    const char* names[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    if (d >= 0 && d < NUM_DAYS) return names[d];
    return "???";
}

// Convert string to Day enum
Day parse_day(const char* str) {
    if (strncmp(str, "Mon", 3) == 0) return MON;
    if (strncmp(str, "Tue", 3) == 0) return TUE;
    if (strncmp(str, "Wed", 3) == 0) return WED;
    if (strncmp(str, "Thu", 3) == 0) return THU;
    if (strncmp(str, "Fri", 3) == 0) return FRI;
    if (strncmp(str, "Sat", 3) == 0) return SAT;
    if (strncmp(str, "Sun", 3) == 0) return SUN;
    return -1;
}

// Add a time slot to schedule
void add_slot(Schedule* sched, Day day, Time start, Time end, int people) {
    TimeSlot* slot = malloc(sizeof(TimeSlot));
    slot->day = day;
    slot->start = start;
    slot->end = end;
    slot->num_people = people;
    slot->next = sched->slots;
    sched->slots = slot;
    sched->total_slots++;
}

// Free all memory in schedule
void free_schedule(Schedule* schedule) {
    if (!schedule) return;
    
    TimeSlot* current = schedule->slots;
    while (current) {
        TimeSlot* temp = current;
        current = current->next;
        free(temp);
    }
    schedule->slots = NULL;
    schedule->total_slots = 0;
}

//Mains to call:

// Read schedule from file
int read_schedule_from_file(const char* filename, Schedule* person) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open %s\n", filename);
        return -1;
    }
    
    person->slots = NULL;
    person->total_slots = 0;
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        
        // Parse day
        char day_str[10];
        if (sscanf(line, "%s", day_str) != 1) continue;
        
        Day day = parse_day(day_str);
        if (day == -1) {
            printf("Warning: Invalid day '%s'\n", day_str);
            continue;
        }
        
        // Find time ranges after day name
        char* times = line;
        while (*times && *times != ' ') times++;  // skip day
        while (*times == ' ') times++;  // skip spaces
        
        if (strlen(times) == 0) continue;  // empty day
        
        // Parse each time range (separated by commas)
        char* range = strtok(times, ",");
        while (range) {
            // Skip spaces
            while (*range == ' ') range++;
            
            int h1, m1, h2, m2;
            if (sscanf(range, "%d:%d-%d:%d", &h1, &m1, &h2, &m2) == 4) {
                Time start = make_time(h1, m1);
                Time end = make_time(h2, m2);
                add_slot(person, day, start, end, 1);
            }
            
            range = strtok(NULL, ",");
        }
    }
    
    fclose(file);
    return person->total_slots;
}

// Check if two time ranges overlap
bool times_overlap(Time s1, Time e1, Time s2, Time e2) {
    int start1 = time_to_minutes(s1);
    int end1 = time_to_minutes(e1);
    int start2 = time_to_minutes(s2);
    int end2 = time_to_minutes(e2);
    
    return !(end1 <= start2 || end2 <= start1);
}

// Find overlap between two time ranges
bool get_overlap(Time s1, Time e1, Time s2, Time e2, Time* out_start, Time* out_end) {
    if (!times_overlap(s1, e1, s2, e2)) return false;
    
    int start1 = time_to_minutes(s1);
    int end1 = time_to_minutes(e1);
    int start2 = time_to_minutes(s2);
    int end2 = time_to_minutes(e2);
    
    int overlap_start = (start1 > start2) ? start1 : start2;
    int overlap_end = (end1 < end2) ? end1 : end2;
    
    // Must be at least 30 minutes
    if (overlap_end - overlap_start < 30) return false;
    
    *out_start = make_time(overlap_start / 60, overlap_start % 60);
    *out_end = make_time(overlap_end / 60, overlap_end % 60);
    return true;
}

// Find common availability between all people
Schedule* find_common_availability(Schedule* people_schedules, int num_people) {
    Schedule* result = malloc(sizeof(Schedule));
    result->slots = NULL;
    result->total_slots = 0;
    
    if (num_people == 0) return result;
    
    // Start with first person's slots
    TimeSlot* slot1 = people_schedules[0].slots;
    
    while (slot1) {
        // For each slot, check overlap with all other people
        bool found[num_people];
        found[0] = true;
        
        for (int p = 1; p < num_people; p++) {
            found[p] = false;
            
            TimeSlot* slot2 = people_schedules[p].slots;
            while (slot2) {
                if (slot1->day == slot2->day) {
                    Time overlap_start, overlap_end;
                    if (get_overlap(slot1->start, slot1->end, 
                                   slot2->start, slot2->end,
                                   &overlap_start, &overlap_end)) {
                        found[p] = true;
                        break;
                    }
                }
                slot2 = slot2->next;
            }
        }
        
        // Count how many people are available
        int count = 0;
        for (int i = 0; i < num_people; i++) {
            if (found[i]) count++;
        }
        
        if (count >= 2) {  // at least 2 people
            add_slot(result, slot1->day, slot1->start, slot1->end, count);
        }
        
        slot1 = slot1->next;
    }
    
    return result;
}

// Rank time slots by number of people
int rank_time_slots(Schedule* people, int num_people, Schedule* ranked_slots) {
    ranked_slots->slots = NULL;
    ranked_slots->total_slots = 0;
    
    // Generate all possible 30-minute slots
    for (Day d = MON; d < NUM_DAYS; d++) {
        for (int h = 8; h <= 16; h++) {
            for (int m = 0; m < 60; m += 30) {
                if (h == 16 && m > 30) break;  // don't go past 17:00
                if (h == 17) break;
                
                Time start = make_time(h, m);
                Time end = make_time(h + (m == 30 ? 1 : 0), (m + 30) % 60);
                
                // Count how many people available for this slot
                int count = 0;
                for (int p = 0; p < num_people; p++) {
                    TimeSlot* slot = people[p].slots;
                    while (slot) {
                        if (slot->day == d && times_overlap(start, end, slot->start, slot->end)) {
                            count++;
                            break;
                        }
                        slot = slot->next;
                    }
                }
                
                if (count > 0) {
                    add_slot(ranked_slots, d, start, end, count);
                }
            }
        }
    }
    
    return ranked_slots->total_slots;
}

// Write availability to file
void write_availability_to_file(const char* filename, Schedule* slots) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot write to %s\n", filename);
        return;
    }
    
    TimeSlot* slot = slots->slots;
    while (slot) {
        fprintf(file, "%s %02d:%02d-%02d:%02d (%d people)\n",
                day_name(slot->day),
                slot->start.hour, slot->start.minute,
                slot->end.hour, slot->end.minute,
                slot->num_people);
        slot = slot->next;
    }
    
    fclose(file);
}

// Print availability table
void print_availability_table(Schedule* slots) {
    printf("\n");
    printf("  meeting schedule:  \n");
    printf("%-5s %-15s %-10s\n", "Day", "Time", "People");
    printf("---------------------\n");
    
    TimeSlot* slot = slots->slots;
    while (slot) {
        printf("%-5s %02d:%02d-%02d:%02d     %d\n",
               day_name(slot->day),
               slot->start.hour, slot->start.minute,
               slot->end.hour, slot->end.minute,
               slot->num_people);
        slot = slot->next;
    }
    
    printf("-----------\n");
    printf("Total slots: %d\n", slots->total_slots);
    printf("\n");
}
