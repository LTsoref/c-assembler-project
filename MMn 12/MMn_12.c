#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

typedef struct {
    long sum;
    int start;
    int end;
} SubarrayResult;

/* Function prototypes */
SubarrayResult Sub_Array(int arr[], int low, int high); /*Recursive Divide & Conquer*/
SubarrayResult Kadane(int arr[], int n); /*Iterative Linear Time*/


int main() 
{   
    SubarrayResult resultK, resultD;
    int *arr;
    int i, j, n, s;
    int sizes[] = {100, 1000, 10000, 100000}; /* Array of different input sizes for empirical testing */
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int num_iterations = 10; /* Requirement: test at least 10 different arrays per size */
    clock_t start, end; /* Variables for CPU time measurement */
    double cpu_time_used, total_time_k, total_time_d;


    srand((unsigned int)time(NULL));


    for (s = 0; s < num_sizes; s++) 
        {
            n = sizes[s]; 

            /* Reset accumulators for each new size N */
            total_time_k = 0;
            total_time_d = 0;

            printf("--- Empirical Results for N = %d ---\n\n", n);

            for (j = 0; j < num_iterations; j++) 
            {   
                /* Allocate memory on the HEAP to prevent Stack Overflow for large N */
                arr = (int*)malloc(n * sizeof(int));
                if (arr == NULL) 
                {
                    printf("Memory allocation failed!\n");
                    return 1;
                }


                /* Fill the array with random integers in the range [-100, 100] */
                for (i = 0; i < n; i++)   
                    arr[i] = (rand() % 201) - 100;
            


                /**
                 * Measure Kadane's Algorithm execution time.
                 * Complexity: O(n)
                 */
                start = clock();
                resultK = Kadane(arr, n);
                end = clock();
                cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
                total_time_k += cpu_time_used; /* Accumulate time for averaging later */
                


                /**
                 * Measure Divide and Conquer Algorithm execution time.
                 * Complexity: O(n log n)
                 */
                start = clock();
                resultD = Sub_Array(arr, 0, n - 1);
                end = clock();
                cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
                total_time_d += cpu_time_used; /* Accumulate time for averaging later */


                /* Clean up allocated memory before program termination */
                free(arr);
            }

            /* Output the averages as required by the assignment */
            printf("AVG Kadane Time: %f seconds\n", total_time_k / num_iterations);
            printf("AVG Divide & Conquer Time: %f seconds\n", total_time_d / num_iterations);
            printf("Sample Kadane Result: Sum = %ld, Range: [%d, %d]\n", resultK.sum, resultK.start, resultK.end);
            printf("Sample Divide & Conquer Result: Sum = %ld, Range: [%d, %d]\n\n", resultD.sum, resultD.start, resultD.end);
        }

    

    return 0;
}




SubarrayResult Sub_Array(int arr[], int low, int high)
{
    int mid, i = 0, j = 0;
    int  sum_left = 0, sum_right = 0, start, end; 
    long Max_Sum = LONG_MIN, max_left = LONG_MIN, max_right = LONG_MIN;

    SubarrayResult left_result, right_result, result;

    if (high == low) 
    {
        result.sum = arr[low];
        result.start = high;
        result.end = low;
        return result; /*Base case: single element*/ 
    }


    mid = (high + low) / 2;

    start = mid;
    end = mid + 1;

    left_result = Sub_Array(arr, low, mid);
    right_result = Sub_Array(arr, mid + 1, high);

    for (i = mid; i >= low; i--) 
    {
        sum_left += arr[i];
        if (sum_left >= max_left) 
        {
            max_left = sum_left;
            start = i;
        }
    }

    for (j = mid + 1; j <= high; j++) 
    {
        sum_right += arr[j];
        if (sum_right >= max_right) 
        {
            max_right = sum_right;
            end = j;
        }
    }


    Max_Sum = max_left + max_right;


    if (left_result.sum >= right_result.sum && left_result.sum >= Max_Sum) 
        return left_result;
    else if (right_result.sum >= left_result.sum && right_result.sum >= Max_Sum) 
        return right_result;
    else 
    {
        result.sum = Max_Sum;
        result.start = start;
        result.end = end;
        return result;
    }
}




SubarrayResult Kadane(int arr[], int n)
{
    int i, start, end, current_start;
    long Max_Sum, Curr_Sum;
    SubarrayResult result;

    Max_Sum = Curr_Sum = arr[0];
    start = end = current_start = 0;

    for (i = 1; i < n; i++) 
    {
        if (arr[i] >= Curr_Sum + arr[i]) 
        {
            Curr_Sum = arr[i];
            current_start = i;
        } 
        else 
            Curr_Sum += arr[i];

    
        if (Curr_Sum > Max_Sum) 
        {
            Max_Sum = Curr_Sum;
            start = current_start;
            end = i;
        }
    }
    result.sum = Max_Sum;
    result.start = start;
    result.end = end;

    return result;
}



