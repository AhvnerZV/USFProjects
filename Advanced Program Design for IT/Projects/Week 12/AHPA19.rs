// AHPA #19: Bowling Balls
// Rust 2021 edition
//
// Goal:
// - Track two groups of bowling balls for Jiffy Lanes using tuples.
// - Children's balls (8 lb) are a fixed set of five colors.
// - Adult balls (12 lb) start with six colors but we "add" one more (lavender).
// - Check whether the children's set includes a blue ball.
// - Print both data structures and the result of the check.
// Ahvner Vazquez

/// Small helper to check membership for a fixed-size 5-tuple of &str.
/// (Tuples don't have iteration methods; we do a direct equality check.)
fn tuple_contains5(t: (&str, &str, &str, &str, &str), q: &str) -> bool {
    t.0 == q || t.1 == q || t.2 == q || t.3 == q || t.4 == q
}

fn main() {
    // Children's 8 lb balls: fixed-size tuple with five known colors.
    let children_balls = ("red", "green", "yellow", "blue", "purple");

    // Adult 12 lb balls: initial fixed-size tuple with six colors.
    let adult_balls_initial = ("gold", "black", "silver", "aqua", "pink", "brown");

    // Tuples are immutable and fixed-size, so we can’t "push" onto them.
    // To "add lavender", construct a NEW tuple that contains all original items + "lavender".
    let adult_balls = (
        adult_balls_initial.0,
        adult_balls_initial.1,
        adult_balls_initial.2,
        adult_balls_initial.3,
        adult_balls_initial.4,
        adult_balls_initial.5,
        "lavender",
    );

    // Check if "blue" is one of the children's ball colors using our helper.
    let has_blue = tuple_contains5(children_balls, "blue");

    // Print the children's tuple using Debug formatting (tuples implement Debug).
    println!("Children's balls (8 lb): {:?}", children_balls);

    // Print the adult tuple after "adding" lavender.
    println!(
        "Adult balls (12 lb), after adding lavender: {:?}",
        adult_balls
    );

    // Print a friendly Yes/No answer for the membership test.
    println!(
        "Do the children's balls include a blue ball? {}",
        if has_blue { "Yes" } else { "No" }
    );
}

/*
Expected output:

Children's balls (8 lb): ("red", "green", "yellow", "blue", "purple")
Adult balls (12 lb), after adding lavender: ("gold", "black", "silver", "aqua", "pink", "brown", "lavender")
Do the children's balls include a blue ball? Yes
*/
