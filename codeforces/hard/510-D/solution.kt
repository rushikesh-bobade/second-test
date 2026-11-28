
import java.io.BufferedReader
import java.io.InputStreamReader
import java.util.StringTokenizer

fun gcd(a: Long, b: Long): Long {
    var x = a
    var y = b

    while (y != 0L) {
        val temp = y
        y = x % y
        x = temp
    }

    return x
}

fun main() {
    val br = BufferedReader(InputStreamReader(System.`in`))

    val n = br.readLine().trim().toInt()

    val lengths = StringTokenizer(br.readLine())
    val costs = StringTokenizer(br.readLine())

    val dp = HashMap<Long, Long>()
    dp[0L] = 0L

    repeat(n) {
        val l = lengths.nextToken().toLong()
        val c = costs.nextToken().toLong()

        val next = HashMap(dp)

        for ((g, cost) in dp) {
            val newGcd = gcd(g, l)
            val newCost = cost + c

            if (newCost < (next[newGcd] ?: Long.MAX_VALUE)) {
                next[newGcd] = newCost
            }
        }

        dp.clear()
        dp.putAll(next)
    }

    println(dp[1L] ?: -1L)
}
