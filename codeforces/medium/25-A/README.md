# IQ test

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow) ![Rating](https://img.shields.io/badge/Rating-*1300-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Beta%20Round%2025%20(Div.%202%20Only)-orange)

## Problem

A. IQ test
time limit per test2 seconds
memory limit per test256 megabytes

Bob is preparing to pass IQ test. The most frequent task in this test is to find out which one of the given  *n*  numbers differs from the others. Bob observed that one number usually differs from the others in evenness. Help Bob — to check his answers, he needs a program that among the given  *n*  numbers finds one that is different in evenness.

Input

The first line contains integer  *n*  (3 ≤  *n*  ≤ 100) — amount of numbers in the task. The second line contains  *n*  space-separated natural numbers, not exceeding 100. It is guaranteed, that exactly one of these numbers differs from the others in evenness.

Output

Output index of number that differs from the others in evenness. Numbers are numbered from 1 in the input order.

Examples
input

```
5
2 4 7 8 10

```

output

```
3

```

input

```
4
1 2 1 1

```

output

```
2

```

## Solution

**Language:** pas  
**Runtime:** 0 ms  
**Memory:** 0 KB  
**Submitted:** 2026-11-28T13:40:39.804Z  

```pas
fun main() {
    val n = readLine()!!.toInt()
    val arr = readLine()!!.trim().split(" ").map { it.toInt() }

    var evenIndex = -1
    var oddIndex = -1
    var evenCount = 0
    var oddCount = 0

    for (i in arr.indices) {
        if (arr[i] % 2 == 0) {
            evenCount++
            evenIndex = i + 1
        } else {
            oddCount++
            oddIndex = i + 1
        }
    }

    if (evenCount == 1) {
        println(evenIndex)
    } else {
        println(oddIndex)
    }
}

```

---

[View on Codeforces](https://codeforces.com/problemset/status?my=on)