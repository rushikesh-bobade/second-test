# Fox And Jumping

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red) ![Rating](https://img.shields.io/badge/Rating-*1900-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Round%20290%20(Div.%202)-orange)

## Problem

D. Fox And Jumping
time limit per test2 seconds
memory limit per test256 megabytes

Fox Ciel is playing a game. In this game there is an infinite long tape with cells indexed by integers (positive, negative and zero). At the beginning she is standing at the cell 0.

There are also  *n*  cards, each card has 2 attributes: length  *l **i*  and cost  *c** i*. If she pays  *c **i*  dollars then she can apply  *i* -th card. After applying  *i* -th card she becomes able to make jumps of length  *l** i*, i. e. from cell  *x*  to cell (*x*  -  *l **i*) or cell (*x*  +  *l** i*).

She wants to be able to jump to any cell on the tape (possibly, visiting some intermediate cells). For achieving this goal, she wants to buy some cards, paying as little money as possible.

If this is possible, calculate the minimal cost.

Input

The first line contains an integer  *n*  (1 ≤  *n*  ≤ 300), number of cards.

The second line contains  *n*  numbers  *l **i*  (1 ≤  *l** i*  ≤ 109), the jump lengths of cards.

The third line contains  *n*  numbers  *c **i*  (1 ≤  *c** i*  ≤ 105), the costs of cards.

Output

If it is impossible to buy some cards and become able to jump to any cell, output -1. Otherwise output the minimal cost of buying such set of cards.

Examples
input

```
3
100 99 9900
1 1 1

```

output

```
2

```

input

```
5
10 20 30 40 50
1 1 1 1 1

```

output

```
-1

```

input

```
7
15015 10010 6006 4290 2730 2310 1
1 1 1 1 1 1 10

```

output

```
6

```

input

```
8
4264 4921 6321 6984 2316 8432 6120 1026
4264 4921 6321 6984 2316 8432 6120 1026

```

output

```
7237

```

Note

In first sample test, buying one card is not enough: for example, if you buy a card with length 100, you can't jump to any cell whose index is not a multiple of 100. The best way is to buy first and second card, that will make you be able to jump to any cell.

In the second sample test, even if you buy all cards, you can't jump to any cell whose index is not a multiple of 10, so you should output -1.

## Solution

**Language:** Java  
**Runtime:** 0 ms  
**Memory:** 0 KB  
**Submitted:** 2026-11-28T13:43:10.098Z  

```java

import java.util.*;
import java.io.*;

public class Main {

    static int gcd(int a, int b) {
        while (b != 0) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] l = new int[n];
        int[] c = new int[n];

        for (int i = 0; i < n; i++) {
            l[i] = sc.nextInt();
        }

        for (int i = 0; i < n; i++) {
            c[i] = sc.nextInt();
        }

        HashMap<Integer, Long> dp = new HashMap<>();
        dp.put(0, 0L);

        for (int i = 0; i < n; i++) {

            HashMap<Integer, Long> ndp = new HashMap<>(dp);

            for (Map.Entry<Integer, Long> entry : dp.entrySet()) {

                int g = entry.getKey();
                long cost = entry.getValue();

                int ng = gcd(g, l[i]);
                long nc = cost + c[i];

                ndp.put(ng, Math.min(
                    ndp.getOrDefault(ng, Long.MAX_VALUE),
                    nc
                ));
            }

            dp = ndp;
        }

        System.out.println(dp.getOrDefault(1, -1L));

        sc.close();
    }
}

```

---

[View on Codeforces](https://codeforces.com/problemset/status?my=on)