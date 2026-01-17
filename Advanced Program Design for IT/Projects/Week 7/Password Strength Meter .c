/*
 * Password Strength Meter Program
 * By Ahvner Vazquez
 *
 * Behavior:
 *  - Input: argv[1] if provided, otherwise "pw.txt" in working dir.
 *  - Output file: report.txt with exact required formatting.
 *  - Stdout: exactly two totals lines (see below).
 *
 * Missing lines order (exact):
 *   Missing: Minimum Length
 *   Missing: Uppercase Letter
 *   Missing: Lowercase Letter
 *   Missing: Number
 *   Missing: Special Character
 *
 * Compile:
 *   gcc -Wall -Wextra -Werror password_strength.c -o password_strength
 *
 * Run:
 *   ./password_strength        # uses pw.txt
 *   ./password_strength otherfile.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Helper checks */
static int has_upper(const char *s) {
    for (size_t i = 0; s[i] != '\0'; ++i) if (isupper((unsigned char)s[i])) return 1;
    return 0;
}
static int has_lower(const char *s) {
    for (size_t i = 0; s[i] != '\0'; ++i) if (islower((unsigned char)s[i])) return 1;
    return 0;
}
static int has_digit(const char *s) {
    for (size_t i = 0; s[i] != '\0'; ++i) if (isdigit((unsigned char)s[i])) return 1;
    return 0;
}
static int has_special(const char *s) {
    const char *specials = "!@#$%^&*()_+-=[]{}|;:'\",.<>/?=";
    for (size_t i = 0; s[i] != '\0'; ++i) if (strchr(specials, s[i])) return 1;
    return 0;
}

/* Process a stream and write report lines */
static void process_stream(FILE *in, FILE *out, int *strong_count, int *weak_count) {
    char line[1024];
    while (fgets(line, sizeof(line), in)) {
        /* remove trailing newline(s) */
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue; /* skip blank lines */

        size_t len = strlen(line);
        int ok_len = (len >= 8);
        int ok_u = has_upper(line);
        int ok_l = has_lower(line);
        int ok_d = has_digit(line);
        int ok_s = has_special(line);

        if (ok_len && ok_u && ok_l && ok_d && ok_s) {
            fprintf(out, "Password: %s - STRONG\n", line);
            (*strong_count)++;
        } else {
            fprintf(out, "Password: %s - WEAK\n", line);
            if (!ok_len) fprintf(out, "Missing: Minimum Length\n");
            if (!ok_u)   fprintf(out, "Missing: Uppercase Letter\n");
            if (!ok_l)   fprintf(out, "Missing: Lowercase Letter\n");
            if (!ok_d)   fprintf(out, "Missing: Number\n");
            if (!ok_s)   fprintf(out, "Missing: Special Character\n");
            (*weak_count)++;
        }
    }
}

int main(int argc, char *argv[]) {
    const char *default_name = "pw.txt"; /* you uploaded this file */ 
    const char *in_name = NULL;

    /* choose input: argv[1] if provided, else use pw.txt */
    if (argc >= 2 && argv[1] != NULL && argv[1][0] != '\0') {
        in_name = argv[1];
    } else {
        in_name = default_name;
    }

    /* open output first so report.txt always exists */
    FILE *fp_out = fopen("report.txt", "w");
    if (!fp_out) {
        return EXIT_FAILURE;
    }

    /* open input (fall back to stdin only if input filename is "-" ) */
    FILE *fp_in = NULL;
    if (strcmp(in_name, "-") == 0) {
        fp_in = stdin;
    } else {
        fp_in = fopen(in_name, "r");
        if (!fp_in) {
            /* If input file doesn't exist, leave empty report and zero totals */
            fclose(fp_out);
            printf("Total Strong Passwords: 0\n");
            printf("Total Weak Passwords: 0\n");
            return EXIT_SUCCESS;
        }
    }

    int strong_count = 0, weak_count = 0;
    process_stream(fp_in, fp_out, &strong_count, &weak_count);

    if (fp_in != stdin) fclose(fp_in);
    fclose(fp_out);

    /* Only totals printed to stdout */
    printf("Total Strong Passwords: %d\n", strong_count);
    printf("Total Weak Passwords: %d\n", weak_count);

    return EXIT_SUCCESS;
}
