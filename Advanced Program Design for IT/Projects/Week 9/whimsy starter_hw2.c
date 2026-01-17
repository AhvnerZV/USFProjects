#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ---------------- Data Model ---------------- */
struct Transmission {
    char sender[50];
    char receiver[50];
    char message[100];
    int checksum;     // computed ASCII-sum % 256 (fingerprint)
    int isCorrupted;  // 0 = clean, 1 = tampered (overall result)
};

/* ---------------- Prototypes ---------------- */
int  parityCheck(char message[]);
int  checksumAlgo(char message[]);
int  charCountCheck(char message[], char target);
void printReport(struct Transmission transmissions[], int n);

/* ---------------- Implementations ---------------- */

int parityCheck(char message[]) {                 // OK if length is ODD
    size_t len = strlen(message);
    return (len % 2 == 1) ? 1 : 0;
}

int checksumAlgo(char message[]) {               // ASCII sum % 256
    unsigned int sum = 0;
    for (const unsigned char *p = (const unsigned char*)message; *p; ++p) {
        sum += *p;
    }
    return (int)(sum % 256);
}

int charCountCheck(char message[], char target) { // case-insensitive count
    int count = 0;
    for (const unsigned char *p = (const unsigned char*)message; *p; ++p) {
        if (tolower(*p) == tolower((unsigned char)target)) {
            ++count;
        }
    }
    return count;
}

void printReport(struct Transmission transmissions[], int n) {
    puts("Welcome to WhimsyTown Secure Message Checker!\n");

    for (int i = 0; i < n; ++i) {
        struct Transmission *t = &transmissions[i];

        int parity_ok   = parityCheck(t->message);
        int checksum    = checksumAlgo(t->message);
        int zcount      = charCountCheck(t->message, 'z');
        int len_parity  = (int)(strlen(t->message) % 2);
        int csum_parity = checksum % 2;
        int checksum_ok = (csum_parity == len_parity); // consistent rule

        t->checksum = checksum;
        t->isCorrupted = !(parity_ok && checksum_ok && (zcount <= 3));

        printf("=== Transmission %d ===\n", i + 1);
        printf("From: %s  ->  To: %s\n", t->sender, t->receiver);
        printf("Message: \"%s\"\n\n", t->message);

        printf("Running error check 1: Parity Check... %s %s\n",
               parity_ok ? "No errors!" : "Tampered!",
               parity_ok ? "Odd length - OK by protocol."
                         : "Even length - suspicious.");

        printf("Running error check 2: Checksum... %s total=%d (mod 256). %s\n",
               checksum_ok ? "No errors!" : "Warning: Unexpected",
               checksum,
               checksum_ok ? "Checksum parity matches length."
                           : "Checksum parity mismatches length.");

        printf("Running error check 3: Character Count... %s %s\n",
               (zcount <= 3) ? "Message length valid." : "Tampered!",
               (zcount <= 3) ? "'z' count within limit."
                             : "Too many 'z' characters detected.");

        printf("\nResult: %s\n\n", t->isCorrupted ? "POSSIBLE TAMPERING" : "CLEAN");
    }

    puts("Thank you for helping protect WhimsyTown from the Rascalians!");
}

int main(void) {
    struct Transmission transmissions[3] = {
        {"Lollipop Tower", "Bubblegum Bridge", "The marshmallows are melting", 0, 0},
        {"Whimsy Labs",    "Taffy Tunnel",     "Zizzle zap zorp zonk",        0, 0},
        {"Candy Corn HQ",  "Mayor's Office",   "Emergency: Rainbow leak",      0, 0}
    };

    printReport(transmissions, 3);
    return 0;
}
