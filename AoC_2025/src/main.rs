mod day_1;
mod day_10;
mod day_11;
mod day_2;
mod day_3;
mod day_4;
mod day_5;
mod day_6;
mod day_7;
mod day_8;
mod day_9;
mod memoizer;

use day_1::Day1;
use day_2::Day2;
use day_3::Day3;
use day_4::Day4;
use day_5::Day5;
use day_6::Day6;
use day_7::Day7;
use day_8::Day8;
use day_9::Day9;
use day_10::Day10;
use day_11::Day11;

pub trait Day {
    fn run(input: String) -> DayResult;
}

pub struct DayResult {
    pub part_1: u64,
    pub part_2: u64,
}

struct DayInfo {
    day: u8,
    run_fn: fn(String) -> DayResult,
}

impl DayInfo {
    fn new(day: u8, run_fn: fn(String) -> DayResult) -> Self {
        DayInfo { day, run_fn }
    }
}

fn main() -> std::process::ExitCode {
    let days: &[DayInfo] = &[
        DayInfo::new(1, Day1::run),
        DayInfo::new(2, Day2::run),
        DayInfo::new(3, Day3::run),
        DayInfo::new(4, Day4::run),
        DayInfo::new(5, Day5::run),
        DayInfo::new(6, Day6::run),
        DayInfo::new(7, Day7::run),
        DayInfo::new(8, Day8::run),
        DayInfo::new(9, Day9::run),
        DayInfo::new(10, Day10::run),
        DayInfo::new(11, Day11::run),
    ];

    let mut args = std::env::args();
    let program = args.next().unwrap_or_else(|| "advent_of_code_2025".into());
    let arg = args.next();
    let selected_day = arg
        .as_deref()
        .and_then(|arg| arg.parse::<u8>().ok())
        .filter(|day| days.iter().any(|info| info.day == *day));
    if args.next().is_some() || (arg.is_some() && selected_day.is_none()) {
        eprintln!("Usage: {program} [day (1-{})]", days.len());
        return std::process::ExitCode::from(2);
    }

    println!("Advent of Code 2025");
    for day_info in days {
        if selected_day.is_some_and(|day| day != day_info.day) {
            continue;
        }
        let input = std::fs::read_to_string(format!("inputs/day_{}.txt", day_info.day))
            .expect("Failed to read input file");
        let result = (day_info.run_fn)(input);
        println!(
            "Day {}:\n\tPart 1: {}\n\tPart 2: {}",
            day_info.day, result.part_1, result.part_2
        );
    }
    std::process::ExitCode::SUCCESS
}
