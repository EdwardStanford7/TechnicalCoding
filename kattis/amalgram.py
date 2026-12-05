word_one = input()
word_two = input()

result = ""
for char in "abcdefghijklmnopqrstuvwxyz":
    num_in_first = word_one.count(char)
    num_in_second = word_two.count(char)

    result += char * max(num_in_first, num_in_second)

print(result)
