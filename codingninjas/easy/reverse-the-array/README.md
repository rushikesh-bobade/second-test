# Reverse The Array

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green)

## Problem

# Reverse The Array
Easy
0/40
Average time to solve is 15m
2227 upvotes
Asked in companies
## Problem statement
Send feedback

Given an array/list 'ARR' of integers and a position ‘M’. You have to reverse the array after that position.

Example:

```
We have an array ARR = {1, 2, 3, 4, 5, 6} and M = 3, considering 0 
based indexing so the subarray {5, 6} will be reversed and our 
output array will be {1, 2, 3, 4, 6, 5}.

```

Detailed explanation (Input/output format, Notes, Images)
 **Constraints:** 

```
1 <= T <= 10
0 <= M <= N <= 5*10^4
-10^9 <= ARR[i] <= 10^9

Time Limit: 1 sec

```

 **Sample Input 1:** 

```
2
6 3
1 2 3 4 5 6
5 2
10 9 8 7 6

```

 **Sample Output 1:** 

```
1 2 3 4 6 5
10 9 8 6 7

```

 **Explanation 1:** 

```
For the first test case, 
Considering 0-based indexing we have M = 3 so the 
subarray[M+1 … N-1] has to be reversed.
Therefore the required output will be {1, 2, 3, 4, 6, 5}.

For the second test case, 
Considering 0-based indexing we have M = 2 so the 
subarray[M+1 … N-1] has to be reversed.
Therefore the required output will be {10, 9, 8, 6, 7}.

```

 **Sample Input 2:** 

```
2
7 3
1 4 5 6 6 7 7 
9 3
10 4 5 2 3 6 1 3 6

```

 **Sample Output 2:** 

```
 1 4 5 6 7 7 6
 10 4 5 2 6 3 1 6 3 

```

 **Hints:** 

```
1. Try to think by creating another array
2. Try to think which elements are beign swapped.

```

## Solution

**Language:** Java  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:18:03.362Z  

```java
import java.util.*;

public class Solution {
    public static void reverseArray(ArrayList<Integer> arr, int m) {

        int left = m + 1;
        int right = arr.size() - 1;

        while (left < right) {
            int temp = arr.get(left);

            arr.set(left, arr.get(right));
            arr.set(right, temp);

            left++;
            right--;
        }
    }
}
```

---

[View on Coding Ninjas](https://www.naukri.com/code360/problems/reverse-the-array_1262298?interviewProblemRedirection=true&leftPanelTabValue=SUBMISSION)