// AHPA: Rust Vectors - Computer Assignments
// Dr. Anderson's Intro to Computers
//
// Requirements Recap:
// - There are 4 computers: Red, Blue, Green, Purple -> store in an array.
// - Create a vector for student names.
// - Add students in this order: Bob, Jane, Ann, Tony.
// - Use a while loop to print which computer is assigned to which student
//   based on matching indexes (0 -> 0, 1 -> 1, etc.).
// - Ann drops the class -> remove Ann from the vector.
// - Print assignments again with a while loop after Ann is removed.
// - No user input. Just print the assignments clearly.
// Ahvner Vazquez

fn main() {
    // 1. Create an array to hold computer names.
    // Arrays in Rust have fixed size and type.
    let computers = ["Red", "Blue", "Green", "Purple"];

    // 2. Create a vector to hold student names.
    // Vectors are growable (unlike arrays), so perfect for registrations.
    let mut students: Vec<&str> = Vec::new();

    // 3. Add students to the vector in the given order.
    students.push("Bob");
    students.push("Jane");
    students.push("Ann");
    students.push("Tony");

    // 4. Use a while loop to print initial assignments.
    // Each student is matched to the computer at the same index.
    println!("Initial assignments:");

    let mut index = 0;
    // Loop while index is within both the students and computers length.
    // (Safe even if those ever differ.)
    while index < students.len() && index < computers.len() {
        println!("{} has {}", students[index], computers[index]);
        index += 1; // move to the next index
    }

    // 5. Ann drops the class.
    // For readability and according to the instructions, print a blank line
    // and a message before the updated assignments.
    println!();
    println!("Ann has dropped the class.\n");

    // Find "Ann" in the vector and remove her.
    // We loop through the vector to find the index where the name is "Ann".
    let mut i = 0;
    while i < students.len() {
        if students[i] == "Ann" {
            // Remove the element at position i.
            // This shifts everything after it to the left.
            students.remove(i);
            // We can break because there's only one "Ann".
            break;
        }
        i += 1;
    }

    // 6. Use another while loop to print updated assignments.
    // Now there are only 3 students, but still 4 computers.
    // We still match by index from 0 upward.
    println!("Updated assignments:");

    let mut index2 = 0;
    while index2 < students.len() && index2 < computers.len() {
        println!("{} has {}", students[index2], computers[index2]);
        index2 += 1;
    }
}

/*
Expected output:

Initial assignments:
Bob has Red
Jane has Blue
Ann has Green
Tony has Purple

Ann has dropped the class.

Updated assignments:
Bob has Red
Jane has Blue
Tony has Green
*/
