#include <stdio.h>
#include <setjmp.h>
#include <time.h>

jmp_buf buf; // Define a global variable to hold the jump buffer
clock_t start_time; // Variable to track start time of each task

void func1() {
    start_time = clock(); // Start timing func1
    printf("In func1\n");
    clock_t end_time = clock(); // End timing func1
    printf("func1 execution time: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);
    longjmp(buf, 1); // Jump to the location saved by setjmp with value 1
}

void func2() {
    start_time = clock(); // Start timing func2
    printf("In func2\n");
    clock_t end_time = clock(); // End timing func2
    printf("func2 execution time: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);
    longjmp(buf, 2); // Jump to the location saved by setjmp with value 2
}

void func3() {
    start_time = clock(); // Start timing func3
    printf("In func3\n");
    clock_t end_time = clock(); // End timing func3
    printf("func3 execution time: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);
}

int main() {
    int val = setjmp(buf); // Save the current execution context in buf
    if (val == 0) {
        func1(); // Initially, jump to func1
    } else if (val == 1) {
        func2(); // Return here after jumping from func1
    } else if (val == 2) {
        func3(); // Return here after jumping from func2
    }
    return 0;
}