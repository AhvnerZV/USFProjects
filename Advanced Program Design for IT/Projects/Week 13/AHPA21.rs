// AHPA Assignment - Squares and Cubes with Functions
//
// Dr. Anderson is preparing to do some math instruction work with a group of 5th graders.
// He wants to teach them about how numbers are both squared and cubed.
// You need to create a program for him that will use functions to do three things
// for each number between 1 and 10:
//
// 1. Display the square of the number.
// 2. State if the result of the square operation is either "Even" or "Odd".
// 3. Display the cube of the number.
// 4. State if the result of the cube operation is either "Even" or "Odd".
//
// Requirements:
// - You MUST use functions to accomplish each task.
// - Do NOT do the square/cube/parity work directly in main for each number.
// - Format the output into columns (or clearly labeled) for readability.
// Student: Ahvner Vazquez

fn main() {
    // Print table header with aligned columns
    println!(
        "{:<6} {:<8} {:<10} {:<8} {:<10}",
        "Num", "Square", "Sq Parity", "Cube", "Cb Parity"
    );
    println!("------------------------------------------------");

    // Loop through numbers 1 to 10 (inclusive)
    for n in 1..=10 {
        // Call function to compute square of n
        let sq = square(n);
        // Call function to compute cube of n
        let cb = cube(n);

        // Call function to determine if square is Even or Odd
        let sq_parity = even_or_odd(sq);
        // Call function to determine if cube is Even or Odd
        let cb_parity = even_or_odd(cb);

        // Print all results in one formatted row
        println!(
            "{:<6} {:<8} {:<10} {:<8} {:<10}",
            n, sq, sq_parity, cb, cb_parity
        );
    }
}

// Function: square
// Purpose: Return n squared (n * n)
fn square(n: i32) -> i32 {
    n * n
}

// Function: cube
// Purpose: Return n cubed (n * n * n)
fn cube(n: i32) -> i32 {
    n * n * n
}

// Function: even_or_odd
// Purpose: Return "Even" if value is divisible by 2, otherwise "Odd"
fn even_or_odd(value: i32) -> &'static str {
    if value % 2 == 0 {
        "Even"
    } else {
        "Odd"
    }
}
