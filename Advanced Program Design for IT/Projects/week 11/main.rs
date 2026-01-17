#![allow(non_snake_case)]

// Ahvner Vazquez

// In this exercise, you will create variables to store the first and last names
// of two people, Ann and Joe. You will also create boolean variables to indicate

fn main() {
    let lastName1 = "Johnson";
    let lastName2 = "Andrews";

    assert!(lastName1 == "Johnson" && lastName2 == "Andrews");
    println!("✅ Last names valid.");

    let firstName1 = "Ann";
    let firstName2 = "Joe";

    let oldEnough1: bool = true;
    let oldEnough2: bool = false;

    assert_eq!(firstName1, "Ann");
    println!("✅ First name 1 (Ann) valid.");

    assert_eq!(oldEnough2, false);
    println!("✅ oldEnough2 correctly set to false (Joe not over 21).");

    println!(
        "Prepared -> lastName1: {}, lastName2: {}, firstName1: {}, firstName2: {}, oldEnough1: {}, oldEnough2: {}",
        lastName1, lastName2, firstName1, firstName2, oldEnough1, oldEnough2
    );
}
