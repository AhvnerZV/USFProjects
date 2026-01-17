/* 
 * COP 3515 – Spring Semester 2023 
 * 
 * Homework #3: Fixing The Problem 
 * 
 * Ahvner Vazquez
 */

use std::fs::File;
use std::io::{BufRead, BufReader};

/// Return the bit at position `pos` (1-based indexing).
/// Hamming uses positions 1–11, so we treat bit 1 as the LSB.
fn get_bit(value: u16, pos: u16) -> u16 {
    (value >> (pos - 1)) & 1
}

/// Set a bit at a specific position to either 0 or 1.
fn set_bit(value: u16, pos: u16, bit: u16) -> u16 {
    if bit == 1 {
        value | (1 << (pos - 1))
    } else {
        value & !(1 << (pos - 1))
    }
}

/// Flip (invert) one bit — used when correcting an error.
fn flip_bit(value: u16, pos: u16) -> u16 {
    value ^ (1 << (pos - 1))
}

/// Encode a single ASCII character into an 11-bit Hamming(11,7) code.
/// Places ASCII's 7 bits into positions 3,5,6,7,9,10,11.
/// Computes parity bits at 1,2,4,8 for even parity.
fn encode_char(ch: char) -> u16 {
    let ascii: u16 = (ch as u8) as u16 & 0x7F;  // Only use lower 7 bits of ASCII.
    let mut code: u16 = 0;

    // Map ASCII bits b0–b6 to Hamming data positions 3,5,6,7,9,10,11.
    if (ascii & (1 << 0)) != 0 { code |= 1 << (3 - 1); }
    if (ascii & (1 << 1)) != 0 { code |= 1 << (5 - 1); }
    if (ascii & (1 << 2)) != 0 { code |= 1 << (6 - 1); }
    if (ascii & (1 << 3)) != 0 { code |= 1 << (7 - 1); }
    if (ascii & (1 << 4)) != 0 { code |= 1 << (9 - 1); }
    if (ascii & (1 << 5)) != 0 { code |= 1 << (10 - 1); }
    if (ascii & (1 << 6)) != 0 { code |= 1 << (11 - 1); }

    // Now compute even parity bits for R1, R2, R4, R8.
    // Each parity bit covers the positions listed in your assignment PDF.

    // R1 covers bits 1,3,5,7,9,11
    let mut ones1 = get_bit(code,1)+get_bit(code,3)+get_bit(code,5)+
                    get_bit(code,7)+get_bit(code,9)+get_bit(code,11);
    code = set_bit(code, 1, ones1 % 2);

    // R2 covers bits 2,3,6,7,10,11
    let mut ones2 = get_bit(code,2)+get_bit(code,3)+get_bit(code,6)+
                    get_bit(code,7)+get_bit(code,10)+get_bit(code,11);
    code = set_bit(code, 2, ones2 % 2);

    // R4 covers bits 4,5,6,7
    let mut ones4 = get_bit(code,4)+get_bit(code,5)+
                    get_bit(code,6)+get_bit(code,7);
    code = set_bit(code, 4, ones4 % 2);

    // R8 covers bits 8,9,10,11
    let mut ones8 = get_bit(code,8)+get_bit(code,9)+
                    get_bit(code,10)+get_bit(code,11);
    code = set_bit(code, 8, ones8 % 2);

    // Final 11-bit Hamming token is stored in the lower bits of this u16.
    code
}

/// Decode one Hamming token, correct one-bit errors, and return:
/// (decoded char, syndrome, original token, corrected token, [parity bits])
fn decode_token(token: u16) -> (char, u16, u16, u16, [u16; 4]) {
    let mut code: u16 = token & 0x07FF;   // Only use lowest 11 bits.
    let original = code;

    // Recompute parity checks (c1,c2,c4,c8) to detect which bit is wrong.
    let c1 = (get_bit(code,1)+get_bit(code,3)+get_bit(code,5)+
              get_bit(code,7)+get_bit(code,9)+get_bit(code,11)) % 2;

    let c2 = (get_bit(code,2)+get_bit(code,3)+get_bit(code,6)+
              get_bit(code,7)+get_bit(code,10)+get_bit(code,11)) % 2;

    let c4 = (get_bit(code,4)+get_bit(code,5)+get_bit(code,6)+
              get_bit(code,7)) % 2;

    let c8 = (get_bit(code,8)+get_bit(code,9)+get_bit(code,10)+
              get_bit(code,11)) % 2;

    // Syndrome tells the bit position that is incorrect (0 = no error).
    let syndrome: u16 = c1 * 1 + c2 * 2 + c4 * 4 + c8 * 8;

    // If syndrome is non-zero, flip the incorrect bit.
    if syndrome != 0 {
        code = flip_bit(code, syndrome);
    }

    // Extract the 7 ASCII bits from data positions.
    let mut ascii: u16 = 0;
    if get_bit(code,3)==1  { ascii |= 1<<0; }
    if get_bit(code,5)==1  { ascii |= 1<<1; }
    if get_bit(code,6)==1  { ascii |= 1<<2; }
    if get_bit(code,7)==1  { ascii |= 1<<3; }
    if get_bit(code,9)==1  { ascii |= 1<<4; }
    if get_bit(code,10)==1 { ascii |= 1<<5; }
    if get_bit(code,11)==1 { ascii |= 1<<6; }

    let ch = ascii as u8 as char;

    (ch, syndrome, original, code, [c1, c2, c4, c8])
}

/// Reads Encoding.txt, encodes each line, prints characters & tokens.
fn run_encoding(filename: &str) {
    let file = File::open(filename).expect("Cannot open encoding file");
    let reader = BufReader::new(file);

    println!("*** ENCODING ***\n");

    for line_result in reader.lines() {
        let line = line_result.unwrap();
        let phrase = line.trim_end();

        if phrase.is_empty() { continue; }

        println!("Phrase: {}", phrase);

        let mut tokens = Vec::new();

        // Encode each character
        for ch in phrase.chars() {
            let token = encode_char(ch);
            println!("Character = {}, token = {}", ch, token);
            tokens.push(token);
        }

        // Group tokens like the sample output
        println!("Hamming Code:");
        for (i, token) in tokens.iter().enumerate() {
            if i % 3 == 0 { print!("\n   "); }
            print!("{:4} {:016b}   ", token, token);
        }
        println!("\n=");
    }
}

/// Reads Decoding.txt, detects/corrects errors, and prints decoded lines.
fn run_decoding(filename: &str) {
    let file = File::open(filename).expect("Cannot open decoding file");
    let reader = BufReader::new(file);

    println!("\n*** DECODING ***\n");

    let mut block = 1;
    let mut line_number = 0;
    let mut decoded = String::new();

    for line in reader.lines() {
        let line = line.unwrap();
        let trimmed = line.trim();

        // "=" marks an end of a phrase
        if trimmed == "=" {
            if !decoded.is_empty() {
                println!("\n==> Decoded message: {}\n", decoded);
                decoded.clear();
            }
            block += 1;
            line_number = 0;
            continue;
        }

        if trimmed.is_empty() { continue; }

        line_number += 1;
        println!("\nProcessing code #{}, line {}: {}", block, line_number, trimmed);

        // Process each 16-bit number on this line
        for num_str in trimmed.split_whitespace() {
            let num: u16 = num_str.parse().unwrap();
            let (ch, syndrome, original, corrected, checks) = decode_token(num);

            if syndrome == 0 {
                println!("Done processing {}", num);
                println!("No transmission errors found in: {}", num);
            } else {
                if checks[0]==1 { println!("R1 Error: {}, {:016b}", num, original); }
                if checks[1]==1 { println!("R2 Error: {}, {:016b}", num, original); }
                if checks[2]==1 { println!("R4 Error: {}, {:016b}", num, original); }
                if checks[3]==1 { println!("R8 Error: {}, {:016b}", num, original); }

                println!("Done processing {}", num);
                println!("Transmission errors found in: {}", num);
                println!("Error in bit position {}", syndrome);
                println!("Token:          {:4}, {:016b}", num, original);
                println!("Corrected byte: {:4}, {:016b}", corrected, corrected);
            }

            decoded.push(ch);
        }
    }

    // final block if file doesn't end with "="
    if !decoded.is_empty() {
        println!("\n==> Decoded message: {}\n", decoded);
    }
}

fn main() {
    run_encoding("Homework #3 - Encoding.txt");
    run_decoding("Homework #3 - Decoding.txt");
}
