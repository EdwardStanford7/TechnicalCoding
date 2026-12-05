num_exercises = int(input())
exercises = [input() for _ in range(num_exercises)]

week = 1
day = 0
current_exercise = 0

rest = "😘"
leg = "🍗"
arm = "Թ"

calendar = ""

for i in range(31):
    if day == 0:
        calendar += "\n" + str(week) + " "

    exercise = exercises[i % num_exercises]

    if "rest" in exercise:
        calendar += rest
    elif "leg" in exercise:
        calendar += leg
    else:
        calendar += arm

    day += 1

    if day == 7:
        day = 0
        week += 1

# Remove trailing newline
calendar = calendar[1:]

print(calendar)
