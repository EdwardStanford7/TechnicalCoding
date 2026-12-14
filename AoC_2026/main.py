import argparse
import sys
import traceback
from pathlib import Path

import day1
import day2
import day3
import day4
import day5
import day6
import day7
import day8
import day9
import day10
import day11

DAYS = (day1, day2, day3, day4, day5, day6, day7, day8, day9, day10, day11)
EMBEDDED_INPUT_DAYS = {5, 8}
INPUTS = Path(__file__).parent / "inputs"


def main():
    parser = argparse.ArgumentParser(description="Run Advent of Code 2026")
    parser.add_argument("day", nargs="?", type=int, help="day to run (default: all)")
    args = parser.parse_args()
    if args.day is not None and not 1 <= args.day <= len(DAYS):
        parser.error(f"day must be between 1 and {len(DAYS)}")

    print("Advent of Code 2026")
    status = 0

    for number, day in enumerate(DAYS, start=1):
        if args.day is not None and number != args.day:
            continue
        try:
            text = ""
            if number not in EMBEDDED_INPUT_DAYS:
                text = (INPUTS / f"day{number}.txt").read_text(encoding="utf-8")
            part1, part2 = day.run(text)
        # A failing solver should not prevent later days from running.
        except Exception:  # noqa: BLE001
            print(f"Day {number} failed:", file=sys.stderr)
            traceback.print_exc()
            status = 1
            continue

        print(f"Day {number}:")
        print(f"\tPart 1: {part1 if part1 is not None else 'Not solved'}")
        print(f"\tPart 2: {part2 if part2 is not None else 'Not solved'}")

    return status


if __name__ == "__main__":
    sys.exit(main())
