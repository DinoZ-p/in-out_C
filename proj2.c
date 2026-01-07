#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {

    double *grades = NULL;
    int count = 0;
	int size = 5;
    double input;
	double sum = 0;
	double average;
    int allocates = 0;
	int frees = 0;
    long bytes_allocated = 0;

	//format
    printf("Enter a list of grades below where each grade is separated by a newline character.\n");
    printf("After the last grade is entered, enter a negative value to end the list.\n");
	//handle no input
    if (scanf("%lf", &input) != 1 || input < 0) {
        printf("The average of 0 grades is 0.000000.\n");
        printf("total heap usage: 0 allocs, 0 frees, 0 bytes allocated\n");
        return 0;
    }
	//when grade is negative
    grades = malloc(sizeof(double) * size);
    if (!grades) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    allocates++;
    bytes_allocated += sizeof(double) * size;
    printf("Allocated %lu bytes to the heap at %p.\n", (unsigned long)(sizeof(double) * size), (void *)grades);

    do {
		// allocate grade and update sum
        grades[count++] = input;
        printf("Stored %f in the heap at %p.\n", input, (void *)&grades[count - 1]);
        sum += input;
		//handle when grades reach allocat size
        if (count == size) {
            printf("Stored %d grades (%lu bytes) to the heap at %p.\n", count, (unsigned long)(sizeof(double) * size), (void *)grades);
            printf("Heap at %p is full.\n", (void *)grades);

            size += 5; //increment size after heap is full
            double *moreGrades = malloc(sizeof(double) * size);
            if (!moreGrades) {
                printf("Memory allocation failed!\n");
                free(grades);
                return 1;
            }
			// allocate more memory
            printf("Allocated %lu bytes to the heap at %p.\n", (unsigned long)(sizeof(double) * size), (void *)moreGrades);
            printf("Copied %d grades from %p to %p.\n", count, (void *)grades, (void *)moreGrades);
            printf("Freed %lu bytes from the heap at %p.\n", (unsigned long)(sizeof(double) * (size - 5)), (void *)grades);

			//copy previous grades to array after increment size
            for (int i = 0; i < count; i++) {
                moreGrades[i] = grades[i];
            }

            free(grades);
            grades = moreGrades;
            allocates++;
            frees++;
			//adjust final bytes allocated
			bytes_allocated += sizeof(double)*size;
        }
    } while (scanf("%lf", &input) && input >= 0);
	// when no grade was entered
    if (count == 0) {
        printf("The average of 0 grades is 0.000000.\n");
    }
	//calculate the avergae of grades
	else {
        average = sum / count;
        printf("The average of %d grades is %f.\n", count, average);
        for (int i = 0; i < count; i++) {
			if (grades[i] >= average) {
				printf("%d. The grade of %.6f is >= the average.\n", i + 1, grades[i]);
			}
			else {
				printf("%d. The grade of %.6f is < the average.\n", i + 1, grades[i]);
			}
        }
    }
	//print total bytes freed and free the memory
    printf("Freed %lu bytes from the heap at %p.\n", (unsigned long)(sizeof(double) * size), (void *)grades);
    free(grades);
    frees++;
	//print total heap usage
    printf("total heap usage: %d allocs, %d frees, %lu bytes allocated\n", allocates, frees, bytes_allocated);

    return 0;
}
