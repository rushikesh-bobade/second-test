# PRIMEDST - Rating 2508

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

### Prime Distance On Tree

You are given a tree. If we select 2 distinct nodes uniformly at random, what's the probability that the distance between these 2 nodes is a prime number?

### Input Format

The first line contains a number  **N** : the number of nodes in this tree. The following  **N** -1 lines contain pairs a[i] and b[i], which means there is an edge with length 1 between a[i] and b[i].

### Output Format

Output a real number denote the probability we want. You'll get accept if the difference between your answer and standard answer is no more than 10^-6.

### Constraints

 **2**  ≤  **N**  ≤  **50,000** 

The input must be a tree.

### Sample 1:
Input
Output

```
5
1 2
2 3
3 4
4 5
```

```
0.5
```

### Explanation:

We have C(5, 2) = 10 choices, and these 5 of them have a prime distance:

1-3, 2-4, 3-5: 2

1-4, 2-5: 3

Note that 1 is not a prime number.

## Solution

**Language:** Java  
**Runtime:** 9.60 s  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:06:13.850Z  

```java

import java.util.*;
import java.io.*;

class Codechef {

    static int n;
    static ArrayList<Integer>[] adj;
    static boolean[] removed;
    static int[] parent, subtree, order;
    static boolean[] prime;
    static long answer = 0;

    static void sieve(int limit) {
        prime = new boolean[limit + 1];
        Arrays.fill(prime, true);
        prime[0] = false;
        prime[1] = false;

        for (int i = 2; i * i <= limit; i++) {
            if (prime[i]) {
                for (int j = i * i; j <= limit; j += i) {
                    prime[j] = false;
                }
            }
        }
    }

    static void fft(double[] re, double[] im, boolean invert) {
        int size = re.length;

        for (int i = 1, j = 0; i < size; i++) {
            int bit = size >> 1;

            while ((j & bit) != 0) {
                j ^= bit;
                bit >>= 1;
            }

            j ^= bit;

            if (i < j) {
                double temp = re[i];
                re[i] = re[j];
                re[j] = temp;

                temp = im[i];
                im[i] = im[j];
                im[j] = temp;
            }
        }

        for (int len = 2; len <= size; len <<= 1) {
            double angle = 2 * Math.PI / len;
            if (!invert) angle = -angle;

            double wr0 = Math.cos(angle);
            double wi0 = Math.sin(angle);

            for (int i = 0; i < size; i += len) {
                double wr = 1;
                double wi = 0;

                for (int j = 0; j < len / 2; j++) {
                    int u = i + j;
                    int v = u + len / 2;

                    double vr = re[v] * wr - im[v] * wi;
                    double vi = re[v] * wi + im[v] * wr;

                    re[v] = re[u] - vr;
                    im[v] = im[u] - vi;

                    re[u] += vr;
                    im[u] += vi;

                    double next = wr * wr0 - wi * wi0;
                    wi = wr * wi0 + wi * wr0;
                    wr = next;
                }
            }
        }

        if (invert) {
            for (int i = 0; i < size; i++) {
                re[i] /= size;
                im[i] /= size;
            }
        }
    }

    static long countPrime(int[] freq) {
        int len = freq.length;

        while (len > 0 && freq[len - 1] == 0) {
            len--;
        }

        if (len == 0) return 0;

        int size = 1;
        while (size < 2 * len - 1) {
            size <<= 1;
        }

        double[] re = new double[size];
        double[] im = new double[size];

        for (int i = 0; i < len; i++) {
            re[i] = freq[i];
        }

        fft(re, im, false);

        for (int i = 0; i < size; i++) {
            double a = re[i];
            double b = im[i];

            re[i] = a * a - b * b;
            im[i] = 2 * a * b;
        }

        fft(re, im, true);

        long result = 0;

        for (int i = 2; i < 2 * len - 1; i++) {
            if (prime[i]) {
                result += Math.round(re[i]);
            }
        }

        return result;
    }

    static int findCentroid(int start) {
        int count = 1;
        order[0] = start;
        parent[start] = -1;

        for (int i = 0; i < count; i++) {
            int u = order[i];

            for (int v : adj[u]) {
                if (!removed[v] && v != parent[u]) {
                    parent[v] = u;
                    order[count++] = v;
                }
            }
        }

        for (int i = count - 1; i >= 0; i--) {
            int u = order[i];
            subtree[u] = 1;

            for (int v : adj[u]) {
                if (!removed[v] && parent[v] == u) {
                    subtree[u] += subtree[v];
                }
            }
        }

        for (int i = 0; i < count; i++) {
            int u = order[i];
            int largest = count - subtree[u];

            for (int v : adj[u]) {
                if (!removed[v] && parent[v] == u) {
                    largest = Math.max(largest, subtree[v]);
                }
            }

            if (largest <= count / 2) return u;
        }

        return start;
    }

    static int[] collectDepths(int start, int par, int capacity) {
        int[] nodes = new int[capacity];
        int[] parents = new int[capacity];
        int[] depths = new int[capacity];

        int[] result = new int[capacity];

        int top = 0;
        int count = 0;

        nodes[top] = start;
        parents[top] = par;
        depths[top] = 1;
        top++;

        while (top > 0) {
            top--;

            int u = nodes[top];
            int p = parents[top];
            int d = depths[top];

            result[count++] = d;

            for (int v : adj[u]) {
                if (!removed[v] && v != p) {
                    nodes[top] = v;
                    parents[top] = u;
                    depths[top] = d + 1;
                    top++;
                }
            }
        }

        return Arrays.copyOf(result, count);
    }

    static void decompose(int start) {
        int centroid = findCentroid(start);

        int componentSize = 0;
        for (int i = 0; i < n; i++) {
            if (!removed[i]) componentSize++;
        }

        removed[centroid] = true;

        int[] allFreq = new int[componentSize + 1];
        allFreq[0] = 1;

        ArrayList<int[]> children = new ArrayList<>();

        for (int v : adj[centroid]) {
            if (!removed[v]) {
                int[] depths = collectDepths(v, centroid, componentSize);

                int max = 0;
                for (int d : depths) max = Math.max(max, d);

                int[] freq = new int[max + 1];

                for (int d : depths) {
                    freq[d]++;
                    allFreq[d]++;
                }

                children.add(freq);
            }
        }

        long current = countPrime(allFreq);

        for (int[] freq : children) {
            current -= countPrime(freq);
        }

        answer += current;

        for (int v : adj[centroid]) {
            if (!removed[v]) {
                decompose(v);
            }
        }
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(
            new InputStreamReader(System.in)
        );

        n = Integer.parseInt(br.readLine().trim());

        adj = new ArrayList[n];

        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int i = 0; i < n - 1; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());

            int u = Integer.parseInt(st.nextToken()) - 1;
            int v = Integer.parseInt(st.nextToken()) - 1;

            adj[u].add(v);
            adj[v].add(u);
        }

        removed = new boolean[n];
        parent = new int[n];
        subtree = new int[n];
        order = new int[n];

        sieve(2 * n);

        decompose(0);

        double total = (double) n * (n - 1) / 2;

        double probability = (answer / 2.0) / total;

        System.out.printf(Locale.US, "%.10f%n", probability);
    }
}

```

---

[View on CodeChef](https://www.codechef.com/problems/PRIMEDST)