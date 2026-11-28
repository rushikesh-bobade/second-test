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
