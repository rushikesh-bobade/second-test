# New Year Chaos

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

It is New Year's Day and people are in line for the Wonderland rollercoaster ride. Each person wears a sticker indicating their *initial* position in the queue from $1$ to $n$. Any person can bribe the person *directly in front* of them to swap positions, but they still wear their original sticker. One person can bribe *at most two others*.  

Determine the minimum number of bribes that took place to get to a given queue order.  Print the number of bribes, or, if anyone has bribed more than two people, print `Too chaotic`.

**Example**  

$q = [1, 2, 3, 5, 4, 6, 7, 8]$   

If person $5$ bribes person $4$, the queue will look like this: $1, 2, 3, 5, 4, 6, 7, 8$.  Only $1$ bribe is required. Print `1`.

$q = [4, 1, 2, 3]$  

Person $4$ had to bribe $3$ people to get to the current position.  Print `Too chaotic`.  

**Function Description**

Complete the function *minimumBribes* in the editor below.  

minimumBribes has the following parameter(s):

- *int q[n]*: the positions of the people after all bribes    

**Returns**  

- No value is returned.  Print the minimum number of bribes necessary or `Too chaotic` if someone has bribed more than $2$ people.  

**Input Format**

The first line contains an integer $t$, the number of test cases.	

Each of the next $t$ pairs of lines are as follows:  
- The first line contains an integer $t$, the number of people in the queue  
- The second line has $n$ space-separated integers describing the final state of the queue.  




**Constraints**

- $1 \le t \le 10$  
- $1 \le n \le 10^5 $

**Subtasks**

For $60\%$ score $1 \le n \le 10^3 $<br>
For $100\%$ score $1 \le n \le 10^5 $

**Output Format**

## Solution

**Language:** Java  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T12:48:35.859Z  

```java
import java.io.*;
import java.math.*;
import java.security.*;
import java.text.*;
import java.util.*;
import java.util.concurrent.*;
import java.util.function.*;
import java.util.regex.*;
import java.util.stream.*;
import static java.util.stream.Collectors.joining;
import static java.util.stream.Collectors.toList;

class Result {

    /*
     * Complete the 'minimumBribes' function below.
     *
     * The function accepts INTEGER_ARRAY q as parameter.
     */

    public static void minimumBribes(List<Integer> q) {
      int bribes = 0;

    for (int i = 0; i < q.size(); i++) {

        // Check if anyone has moved forward more than 2 positions
        if (q.get(i) - (i + 1) > 2) {
            System.out.println("Too chaotic");
            return;
        }

        // Check for bribes
        for (int j = Math.max(0, q.get(i) - 2); j < i; j++) {
            if (q.get(j) > q.get(i)) {
                bribes++;
            }
        }
    }

    System.out.println(bribes);

    }

}

public class Solution {
    public static void main(String[] args) throws IOException {
        BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(System.in));

        int t = Integer.parseInt(bufferedReader.readLine().trim());

        IntStream.range(0, t).forEach(tItr -> {
            try {
                int n = Integer.parseInt(bufferedReader.readLine().trim());

                List<Integer> q = Stream.of(bufferedReader.readLine().replaceAll("\\s+$", "").split(" "))
                    .map(Integer::parseInt)
                    .collect(toList());

                Result.minimumBribes(q);
            } catch (IOException ex) {
                throw new RuntimeException(ex);
            }
        });

        bufferedReader.close();
    }
}

```

---

[View on HackerRank](https://www.hackerrank.com/challenges/new-year-chaos/problem)