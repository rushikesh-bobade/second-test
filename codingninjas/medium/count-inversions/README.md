# Count Inversions

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

# Count Inversions
Moderate
0/80
Average time to solve is 40m
Contributed by
Deep
770 upvotes
Asked in companies
## Problem statement
Send feedback

For a given integer array/list 'ARR' of size 'N' containing all distinct values, find the total number of 'Inversions' that may exist.

An inversion is defined for a pair of integers in the array/list when the following two conditions are met.

```
A pair ('ARR[i]', 'ARR[j]') is said to be an inversion when:

1. 'ARR[i] > 'ARR[j]' 
2. 'i' < 'j'

Where 'i' and 'j' denote the indices ranging from [0, 'N').

```

Detailed explanation (Input/output format, Notes, Images)
 **Constraints :** 

```
1 <= N <= 10^5 
1 <= ARR[i] <= 10^9

Where 'ARR[i]' denotes the array element at 'ith' index.

Time Limit: 1 sec

```

 **Sample Input 1 :** 

```
3
3 2 1

```

 **Sample Output 1 :** 

```
3

```

 **Explanation of Sample Output 1:** 

```
We have a total of 3 pairs which satisfy the condition of inversion. (3, 2), (2, 1) and (3, 1).

```

 **Sample Input 2 :** 

```
5
2 5 1 3 4

```

 **Sample Output 2 :** 

```
4

```

 **Explanation of Sample Output 1:** 

```
We have a total of 4 pairs which satisfy the condition of inversion. (2, 1), (5, 1), (5, 3) and (5, 4).

```

 **Hints:** 

```
1. Start with the brute force approach.
2. Use a modified merge sort.
3. Iterate through the elements in sorted order and use a Fenwick tree to track the inversions.

```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:18:42.265Z  

```cpp
long long merge(long long *arr, long long *temp,
                int left, int mid, int right) {

    int i = left;
    int j = mid + 1;
    int k = left;

    long long invCount = 0;

    while (i <= mid && j <= right) {

        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];

            // All remaining elements in the left half
            // form inversions with arr[j - 1]
            invCount += (mid - i + 1);
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int x = left; x <= right; x++) {
        arr[x] = temp[x];
    }

    return invCount;
}

long long mergeSort(long long *arr, long long *temp,
                    int left, int right) {

    long long invCount = 0;

    if (left < right) {
        int mid = left + (right - left) / 2;

        invCount += mergeSort(arr, temp, left, mid);
        invCount += mergeSort(arr, temp, mid + 1, right);

        invCount += merge(arr, temp, left, mid, right);
    }

    return invCount;
}

long long getInversions(long long *arr, int n) {
    long long *temp = new long long[n];

    long long result = mergeSort(arr, temp, 0, n - 1);

    delete[] temp;

    return result;
}
```

---

[View on Coding Ninjas](https://www.naukri.com/code360/problems/count-inversions_615?interviewProblemRedirection=true&leftPanelTabValue=SUBMISSION)