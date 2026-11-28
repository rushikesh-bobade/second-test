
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
