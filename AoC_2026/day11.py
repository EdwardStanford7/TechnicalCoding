class Range:
    def __init__(self, lower, upper):
        self.lower = lower
        self.upper = upper

    def intersect(self, other):
        if self.upper < other.lower or self.lower > other.upper:
            return None

        return Range(max(self.lower, other.lower), min(self.upper, other.upper))

    def should_merge(self, other):
        return (
            self.intersect(other) != None
            or self.lower == other.upper + 1
            or self.upper + 1 == other.lower
        )

    def union(self, other):
        # Don't want to deal with unioning disjoint ranges
        assert self.should_merge(other)
        return Range(min(self.lower, other.lower), max(self.upper, other.upper))

    def move(self, amount):
        return Range(self.lower + amount, self.upper + amount)

    def negate(self):
        return Range(-self.upper, -self.lower)

    def __len__(self):
        return self.upper - self.lower + 1  # Ranges are inclusive on both ends

    def __str__(self):
        return f"[{self.lower}, {self.upper}]"

    def __repr__(self):
        return f"Range(lower={self.lower!r}, upper={self.upper!r})"


def merge_ranges(ranges, new_range):
    if new_range == None:
        return ranges

    to_merge = []
    rest = []

    for range in ranges:
        if new_range.should_merge(range):
            to_merge.append(range)
        else:
            rest.append(range)

    for range in to_merge:
        new_range = new_range.union(range)

    rest.append(new_range)

    return rest


def reverse_instruction(ranges, instruction):
    [constant, op, cond, threshold] = instruction
    new = []
    for range in ranges:
        if op == "+":
            if cond == "<":
                left = range.intersect(Range(float("-inf"), threshold + constant - 1))
                if left:
                    new = merge_ranges(new, left.move(constant))
                right = range.intersect(Range(threshold, float("inf")))
                new = merge_ranges(new, right)
            elif cond == ">":
                left = range.intersect(Range(float("-inf"), threshold))
                new = merge_ranges(new, left)
                right = range.intersect(Range(threshold + constant + 1, float("inf")))
                if right:
                    new = merge_ranges(new, right.move(-constant))
            else:  # cond is None
                new = merge_ranges(new, range.move(-constant))
        elif op == "-":
            if cond == "<":
                left = range.intersect(Range(-threshold + constant + 1, float("inf")))
                if left:
                    new = merge_ranges(new, left.negate().move(constant))
                right = range.intersect(Range(threshold, float("inf")))
                new = merge_ranges(new, right)
            elif cond == ">":
                left = range.intersect(Range(float("-inf"), threshold))
                new = merge_ranges(new, left)
                right = range.intersect(Range(float("-inf"), -threshold + constant - 1))
                if right:
                    new = merge_ranges(new, left.negate().move(constant))
            else:  # cond is None
                new = merge_ranges(new, range.move(-constant).negate())

    # print(f"moved from {ranges} to {new} with {instruction}")
    return new


def execute_instruction(input, instruction):
    [constant, op, cond, threshold] = instruction
    if (
        cond is None
        or (cond == "<" and input < threshold)
        or (cond == ">" and input > threshold)
    ):
        return input + constant if op == "+" else constant - input
    return input


def parse_instructions(text):
    program = []
    for line in text.splitlines():
        if "if" in line:
            [_, _, left, op, right, _, _, cond, threshold] = line.split(" ")
            program.append(
                (int(right), op, cond, int(threshold))
                if op == "+"
                else (int(left), op, cond, int(threshold))
            )
        else:
            [_, _, left, op, right] = line.split(" ")
            program.append(
                (int(right), op, None, None)
                if op == "+"
                else (int(left), op, None, None)
            )
    return program


def run(text):
    program = parse_instructions(text)

    part1 = 2026
    for instruction in program:
        part1 = execute_instruction(part1, instruction)

    inputs = [Range(2026, 2026)]
    for i, instruction in enumerate(reversed(program)):
        inputs = reverse_instruction(inputs, instruction)
        print(f"{i}")
    part2 = sum(len(range) for range in inputs)

    return part1, part2
