#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to calculate turnaround time and response time using FIFO scheduling
void fifo(int processes[], int n, int burst_time[], int arrival_time[]) {
    int turnaround_time[n], response_time[n]; // Arrays for turnaround and response times
    int total_tat = 0, total_rt = 0; // Variables for total turnaround and response times
    int current_time = 0; // Track current time

    // Calculate response and turnaround times for all processes
    for (int i = 0; i < n; i++) {
        // If CPU is free before process arrives, jump to arrival time
        if (current_time < arrival_time[i]) {
            current_time = arrival_time[i];
        }

        response_time[i] = current_time - arrival_time[i]; // Response time is how long it waited after arriving
        turnaround_time[i] = response_time[i] + burst_time[i]; // Turnaround time is response time + burst time

        current_time += burst_time[i]; // Advance current time by burst time

        total_tat += turnaround_time[i]; // Accumulate total turnaround time
        total_rt += response_time[i]; // Accumulate total response time
    }

    // Display process details
    printf("Process\tArrival Time\tBurst Time\tTurnaround Time\tResponse Time\n");
    for (int i = 0; i < n; i++)
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", processes[i], arrival_time[i], burst_time[i], turnaround_time[i], response_time[i]);

    // Print average times
    printf("Average turnaround time = %.2f\n", (float)total_tat / n);
    printf("Average response time = %.2f\n", (float)total_rt / n);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int processes[] = {1, 2, 3}; // Process IDs
    int burst_time[] = {10, 5, 8}; // Burst times for each process
    int n = sizeof(processes) / sizeof(processes[0]); // Number of processes

    // Generate random arrival times between 0 and 10
    int arrival_time[n];
    for (int i = 0; i < n; i++) {
        arrival_time[i] = rand() % 11; // Random number between 0 and 10
    }


    fifo(processes, n, burst_time, arrival_time); // Call the FIFO function

    return 0;
}