
using System;

public class Test
{
    public static void Main()
    {
        int t = int.Parse(Console.ReadLine());

        while (t-- > 0)
        {
            int n = int.Parse(Console.ReadLine());

            int[] ans = new int[n];

            int left = 0;
            int right = n - 1;

            int num = n;

            while (left < right)
            {
                ans[left] = num--;
                ans[right] = num--;

                left++;
                right--;
            }

            if (left == right)
            {
                ans[left] = num;
            }

            Console.WriteLine(string.Join(" ", ans));
        }
    }
}
