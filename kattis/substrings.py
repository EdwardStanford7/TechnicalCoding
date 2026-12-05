def print_states(states):
    """Print the six bits represented by each prefix-state bitmask."""
    print("\t" + "\t".join(str(state) for state in states))
    for index, char in enumerate("abcdef"):
        bit = 1 << index
        print(char + "\t" + "\t".join(
            str(bool(state & bit)) for state in states
        ))


def count_even_substrings(string):
    num_even_substrings = 0

    for i in range(64):
        states = [0] * len(string)
        states[0] = i
        
        for j in range(1, len(string)):
            bitmask = 1 << (ord(string[j]) - 97)
            states[j] = states[j-1] ^ bitmask

        # print("Checking substring " + string)
        # print("State for combination " + str(i))
        # print_states(states)

        for state in states:
            if state == 0:
                num_even_substrings += 1
                # print("found even substring")

    return num_even_substrings


string = input()
num_queries = int(input())

for _ in range(num_queries):
    query = input().split()

    if query[0] == '1':
        print(count_even_substrings(string[(int(query[1]) - 1):(int(query[2]))]))
    elif query[0] == '2':
        index = int(query[1]) - 1
        string = string[:index] + query[2] + string[index + 1:]
