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

**Language:** Go  
**Runtime:** 3 ms  
**Memory:** 2.2 MB  
**Submitted:** 2026-11-28T12:47:02.010Z  

```go
package main

import (
    "bufio"
    "fmt"
    "io"
    "os"
    "strconv"
    "strings"
)

/*
 * Complete the 'minimumBribes' function below.
 *
 * The function accepts INTEGER_ARRAY q as parameter.
 */

func minimumBribes(q []int32) {
    bribes := 0

    for i := 0; i < len(q); i++ {

        // Check if a person has moved forward more than 2 positions
        if q[i]-int32(i+1) > 2 {
            fmt.Println("Too chaotic")
            return
        }

        // Check how many people bribed this person
        start := q[i] - 2
        if start < 1 {
            start = 1
        }

        for j := start - 1; j < int32(i); j++ {
            if q[j] > q[i] {
                bribes++
            }
        }
    }

    fmt.Println(bribes)

}

func main() {
    reader := bufio.NewReaderSize(os.Stdin, 16 * 1024 * 1024)

    tTemp, err := strconv.ParseInt(strings.TrimSpace(readLine(reader)), 10, 64)
    checkError(err)
    t := int32(tTemp)

    for tItr := 0; tItr < int(t); tItr++ {
        nTemp, err := strconv.ParseInt(strings.TrimSpace(readLine(reader)), 10, 64)
        checkError(err)
        n := int32(nTemp)

        qTemp := strings.Split(strings.TrimSpace(readLine(reader)), " ")

        var q []int32

        for i := 0; i < int(n); i++ {
            qItemTemp, err := strconv.ParseInt(qTemp[i], 10, 64)
            checkError(err)
            qItem := int32(qItemTemp)
            q = append(q, qItem)
        }

        minimumBribes(q)
    }
}

func readLine(reader *bufio.Reader) string {
    str, _, err := reader.ReadLine()
    if err == io.EOF {
        return ""
    }

    return strings.TrimRight(string(str), "\r\n")
}

func checkError(err error) {
    if err != nil {
        panic(err)
    }
}

```

---

[View on HackerRank](https://www.hackerrank.com/challenges/new-year-chaos/problem)