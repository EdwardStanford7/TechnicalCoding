[a3, a4, a5] = list(map(int, input().split()))

a0 = a3 - a5 + a4
a1 = a4 - a3
a2 = a5 - a4

print(f"{a0} {a1} {a2}")
