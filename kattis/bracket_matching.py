length = int(input())
char_stack = []
for char in list(input()):
    if char == "(" or char == "{" or char == "[":
        char_stack.append(char)
        continue

    if len(char_stack) == 0:
        print("Invalid")
        exit(0)

    top_char = char_stack.pop()

    if (
        (char == ")" and top_char != "(")
        or (char == "}" and top_char != "{")
        or (char == "]" and top_char != "[")
    ):
        print("Invalid")
        exit(0)

if len(char_stack) != 0:
    print("Invalid")
    exit(0)

print("Valid")
