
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
