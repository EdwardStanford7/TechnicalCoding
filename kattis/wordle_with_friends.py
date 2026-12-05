def word_matches_guess(guess, feedback, word):
    guess = list(guess)
    feedback = list(feedback)
    word = list(word)

    yellow_chars = []
    for i in range(5):
        if feedback[i] == "G":
            if word[i] != guess[i]:
                return False
            else:
                word[i] = "-"
                guess[i] = "-"
        if feedback[i] == "Y":
            yellow_chars.append(guess[i])
        if feedback[i] == "-" and guess[i] in word:
            return False

    for char in yellow_chars:
        if char not in word:
            return False

    return True


[num_guesses, num_guessable_words] = list(map(int, input().split()))
guesses = [input() for i in range(num_guesses)]
guessable_words = [input() for i in range(num_guessable_words)]

print()

for word in guessable_words:
    print("\nchecking " + word)
    word_is_valid = True
    for line in guesses:
        [guess, feedback] = line.split()
        if not word_matches_guess(guess, feedback, word):
            print("word didn't match guess")
            word_is_valid = False
            break
    if word_is_valid:
        print(word)
