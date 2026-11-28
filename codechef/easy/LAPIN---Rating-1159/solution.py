
t = int(input())

for _ in range(t):
    s = input().strip()

    n = len(s)

    left = s[:n // 2]
    right = s[(n + 1) // 2:]

    if sorted(left) == sorted(right):
        print("YES")
    else:
        print("NO")
