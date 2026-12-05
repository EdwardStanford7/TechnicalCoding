[num_students, hours_open, target_days] = list(map(int, input().split()))
students = [int(input()) for i in range(num_students)]
full_pass_sum = sum(students)

full_pass_sum = sum(students)

# Precompute where each student will end when starting a new day
day_start_end_mapping = [(-1, -1)] * num_students
current_start = 0
current_end = 0
current_sum = 0
completed_passes = 0

while current_start < num_students:
    # When the window is aligned, skip every full pass that still fits.
    if current_start == current_end and full_pass_sum != 0:
        full_passes = (hours_open - current_sum) // full_pass_sum
        current_sum += full_passes * full_pass_sum
        completed_passes += full_passes

    if current_sum + students[current_end] <= hours_open:
        current_sum += students[current_end]
        current_end += 1

        if current_end == num_students:
            current_end = 0
            completed_passes += 1
    else:
        day_start_end_mapping[current_start] = (current_end, completed_passes)
        current_sum -= students[current_start]
        current_start += 1
    
# Calculate number of passes in target days
days = 0
total_passes = 0
current_student = 0

wraparound_days = 0
wraparound_passes = 0
student_starts = [(-1, -1)] * num_students

# Search for a cycle
while days < target_days:
    if student_starts[current_student] != (-1, -1):
        start_days, start_passes = student_starts[current_student]
        wraparound_days = days - start_days
        wraparound_passes = total_passes - start_passes
        break
    
    student_starts[current_student] = (days, total_passes)

    (new_student, passes_done) = day_start_end_mapping[current_student]

    current_student = new_student
    total_passes += passes_done
    days += 1

# Clean up anything left after the cycle
if wraparound_days != 0:
    days_left = target_days - days
    total_passes += wraparound_passes * (days_left // wraparound_days)
    days += wraparound_days * (days_left // wraparound_days)

    while days < target_days:
        (new_student, passes_done) = day_start_end_mapping[current_student]

        current_student = new_student
        total_passes += passes_done
        days += 1

print(total_passes)
    
