def run(text):
    program = []
    reverse_program = []
    for line in text.splitlines():
        if "if" in line:
            [_, _, left, op, right, _, _, cond_op, compare] = line.split(" ")
            match (op, cond_op):
                case ("+", "<"):
                    program.append(
                        lambda x, right=right, compare=compare: (
                            (x + int(right)) if x < int(compare) else x
                        )
                    )
                    reverse_program.append(
                        lambda y, right=right, compare=compare: (
                            {y - int(right)} if y < int(compare) + int(right) else set()
                        ).union({y} if y >= int(compare) else set())
                    )
                case ("+", ">"):
                    program.append(
                        lambda x, right=right, compare=compare: (
                            (x + int(right)) if x > int(compare) else x
                        )
                    )
                    reverse_program.append(
                        lambda y, right=right, compare=compare: (
                            {y - int(right)} if y > int(compare) + int(right) else set()
                        ).union({y} if y <= int(compare) else set())
                    )
                case ("-", "<"):
                    program.append(
                        lambda x, left=left, compare=compare: (
                            (int(left) - x) if x < int(compare) else x
                        )
                    )
                    reverse_program.append(
                        lambda y, left=left, compare=compare: (
                            {int(left) - y} if y > int(compare) - int(left) else set()
                        ).union({y} if y >= int(compare) else set())
                    )
                case ("-", ">"):
                    program.append(
                        lambda x, left=left, compare=compare: (
                            (int(left) - x) if x > int(compare) else x
                        )
                    )
                    reverse_program.append(
                        lambda y, left=left, compare=compare: (
                            {y, int(left) - y}
                            if y <= int(compare)
                            else (
                                {int(left) - y} if y < int(left) - int(compare) else {}
                            )
                        )
                    )
        else:
            [_, _, left, op, right] = line.split(" ")
            match op:
                case "+":
                    program.append(lambda x, right=right: x + int(right))
                    reverse_program.append(lambda y, right=right: {y - int(right)})
                case "-":
                    program.append(lambda x, left=left: int(left) - x)
                    reverse_program.append(lambda y, left=left: {int(left) - y})
    reverse_program.reverse()

    def evaluate_program(input):
        for instruction in program:
            input = instruction(input)
        return input

    def evaluate_backwards_program(input):
        current = {input}
        next_step = set()
        for i, instruction in enumerate(reverse_program):
            for num in current:
                next_step.update(instruction(num))
            current = next_step
            next_step = set()
        return current

    part1 = evaluate_program(2026)
    part2 = len(evaluate_backwards_program(2026))

    return part1, part2
