# Ehab's REAL Number Theory Problem

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red) ![Rating](https://img.shields.io/badge/Rating-*2600-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Round%20628%20(Div.%202)-orange)

## Problem

E. Ehab's REAL Number Theory Problem
time limit per test3 seconds
memory limit per test256 megabytes

You are given an array $$$a$$$ of length $$$n$$$ that has a special condition: every element in this array has at most 7 divisors. Find the length of the shortest non-empty subsequence of this array product of whose elements is a perfect square.

A sequence $$$a$$$ is a subsequence of an array $$$b$$$ if $$$a$$$ can be obtained from $$$b$$$ by deletion of several (possibly, zero or all) elements.

Input

The first line contains an integer $$$n$$$ ($$$1 \le n \le 10^5$$$) — the length of $$$a$$$.

The second line contains $$$n$$$ integers $$$a_1$$$, $$$a_2$$$, $$$\ldots$$$, $$$a_{n}$$$ ($$$1 \le a_i \le 10^6$$$) — the elements of the array $$$a$$$.

Output

Output the length of the shortest non-empty subsequence of $$$a$$$ product of whose elements is a perfect square. If there are several shortest subsequences, you can find any of them. If there's no such subsequence, print "-1".

Examples
input

```
3
1 4 6

```

output

```
1
```

input

```
4
2 3 6 6

```

output

```
2
```

input

```
3
6 15 10

```

output

```
3
```

input

```
4
2 3 5 7

```

output

```
-1
```

Note

In the first sample, you can choose a subsequence $$$[1]$$$.

In the second sample, you can choose a subsequence $$$[6, 6]$$$.

In the third sample, you can choose a subsequence $$$[6, 15, 10]$$$.

In the fourth sample, there is no such subsequence.

## Solution

**Language:** Java  
**Runtime:** 0 ms  
**Memory:** 0 KB  
**Submitted:** 2026-11-28T14:44:45.438Z  

```java

import java.io.*;
import java.util.*;

public class Main {

    static final int MAX = 1000000;
    static int[] spf = new int[MAX + 1];

    static void sieve() {
        for (int i = 2; i <= MAX; i++) {
            if (spf[i] == 0) {
                spf[i] = i;

                if ((long) i * i <= MAX) {
                    for (int j = i * i; j <= MAX; j += i) {
                        if (spf[j] == 0) {
                            spf[j] = i;
                        }
                    }
                }
            }
        }
    }

    static int reduce(int x) {
        int result = 1;

        while (x > 1) {
            int p = spf[x];
            int count = 0;

            while (x % p == 0) {
                x /= p;
                count++;
            }

            if (count % 2 == 1) {
                result *= p;
            }
        }

        return result;
    }

    public static void main(String[] args) throws IOException {

        BufferedReader br = new BufferedReader(
            new InputStreamReader(System.in)
        );

        int n = Integer.parseInt(br.readLine().trim());

        StringTokenizer st = new StringTokenizer(br.readLine());

        int[] a = new int[n];

        for (int i = 0; i < n; i++) {
            a[i] = Integer.parseInt(st.nextToken());
        }

        sieve();

        // Smallest possible graph: prime vertices up to 1000.
        List<Integer>[] graph = new ArrayList[1001];

        for (int i = 0; i <= 1000; i++) {
            graph[i] = new ArrayList<>();
        }

        for (int x : a) {

            int v = reduce(x);

            if (v == 1) {
                System.out.println(1);
                return;
            }

            int p = spf[v];
            int q = v / p;

            graph[p].add(q);
            graph[q].add(p);
        }

        int answer = Integer.MAX_VALUE;

        int[] dist = new int[1001];
        int[] parent = new int[1001];

        for (int start = 2; start <= 1000; start++) {

            if (graph[start].isEmpty()) {
                continue;
            }

            Arrays.fill(dist, -1);
            Arrays.fill(parent, -1);

            Queue<Integer> queue = new ArrayDeque<>();

            dist[start] = 0;
            queue.offer(start);

            while (!queue.isEmpty()) {

                int u = queue.poll();

                if (2 * dist[u] + 1 >= answer) {
                    continue;
                }

                for (int v : graph[u]) {

                    if (dist[v] == -1) {

                        dist[v] = dist[u] + 1;
                        parent[v] = u;

                        queue.offer(v);

                    } else if (parent[u] != v) {

                        answer = Math.min(
                            answer,
                            dist[u] + dist[v] + 1
                        );
                    }
                }
            }
        }

        System.out.println(
            answer == Integer.MAX_VALUE ? -1 : answer
        );
    }
}

```

---

[View on Codeforces](https://codeforces.com/problemset/status?my=on)