#include "schedule.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    printf(" meeting scheduler \n\n");
    
    // Test Case 1: Read schedules from files
    printf("Test 1: Reading the schedules from files\n");
    
    Schedule person1, person2, person3;
    
    int result1 = read_schedule_from_file("person1.txt", &person1);
    int result2 = read_schedule_from_file("person2.txt", &person2);
    int result3 = read_schedule_from_file("person3.txt", &person3);
    
    if (result1 < 0 || result2 < 0 || result3 < 0) {
        printf("Error reading files. Make sure person1.txt, person2.txt, person3.txt exist.\n");
        return 1;
    }
    
    printf("Person 1: %d time slots\n", person1.total_slots);
    printf("Person 2: %d time slots\n", person2.total_slots);
    printf("Person 3: %d time slots\n", person3.total_slots);
    
    // Test Case 2: Find common availability
    printf("\nTest 2: Finding common availability\n");
    
    Schedule people[3] = {person1, person2, person3};
    Schedule* common = find_common_availability(people, 3);
    
    printf("Found %d common time slots\n", common->total_slots);
    
    // Test Case 3: Rank all time slots
    printf("\nTest 3: Ranking all time slots by availability\n");
    
    Schedule ranked;
    rank_time_slots(people, 3, &ranked);
    
    printf("Generated %d ranked time slots\n", ranked.total_slots);
    
    // Test Case 4: Write to file
    printf("\nTest 4: Writing results to file\n");
    
    write_availability_to_file("output.txt", &ranked);
    printf("Results written to output.txt\n");
    
    // Test Case 5: Print table
    printf("\nTest 5: Printing availability table\n");
    
    print_availability_table(&ranked);
    
    // Cleanup (no leaks)
    free_schedule(&person1);
    free_schedule(&person2);
    free_schedule(&person3);
    free_schedule(common);
    free(common);
    free_schedule(&ranked);
    
    printf("All tests completed!\n");
    
    return 0;
}
