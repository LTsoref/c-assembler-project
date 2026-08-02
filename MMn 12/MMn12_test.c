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
    int i, n;
    int *arr;
    printf("Enter the size of the array:\n");
    scanf("%d", &n);
    printf("Enter the elements of the array:\n");
    arr = (int *)malloc(n * sizeof(int));
    for (i = 0; i < n; i++) 
        scanf("%d", &arr[i]);
    
    resultD = Sub_Array(arr, 0, n - 1);
    resultK = Kadane(arr, n);

    printf("\n-----------Results-----------\n");

    printf("Divide & Conquer: Maximum subarray sum is %ld, starting at index %d and ending at index %d\n\n", resultD.sum, resultD.start, resultD.end);
    printf("Kadane's Algorithm: Maximum subarray sum is %ld, starting at index %d and ending at index %d\n", resultK.sum, resultK.start, resultK.end);
    
    free(arr);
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

    return result;;
}
