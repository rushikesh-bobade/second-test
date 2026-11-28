
import java.util.*;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        long[] count = new long[100001];

        for (int i = 0; i < n; i++) {
            int x = sc.nextInt();
            count[x] += x;
        }

        long[] dp = new long[100001];

        dp[1] = count[1];

        for (int i = 2; i <= 100000; i++) {
            dp[i] = Math.max(
                dp[i - 1],
                dp[i - 2] + count[i]
            );
        }

        System.out.println(dp[100000]);

        sc.close();
    }
}
