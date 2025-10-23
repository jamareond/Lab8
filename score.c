
#include <stdio.h>

int main(void) {
    int sc;

    while (1) {
        printf("Enter the NFL score (Enter 1 to stop): ");

        if (scanf("%d", &sc) != 1) {
            // eat the junk and keep going
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        if (sc == 1) {
            // spec says 1 ends the program
            break;
        }

        if (sc < 0) {
            printf("Invalid score: negative numbers don’t make sense.\n");
            continue;
        }
        if (sc == 0) {
            // technically some games end 0, but no scoring plays → nothing to list
            printf("No combinations found for 0.\n");
            continue;
        }

        printf("Possible combinations of scoring plays if a team’s score is %d:\n", sc);

        // counts for each type:
        // a = TD+2 (8 pts), b = TD+FG (7), c = TD (6), d = FG (3), e = Safety (2)
        int found = 0;
        for (int a = 0; a * 8 <= sc; a++) {
            for (int b = 0; b * 7 <= sc; b++) {
                for (int c = 0; c * 6 <= sc; c++) {
                    for (int d = 0; d * 3 <= sc; d++) {
                        for (int e = 0; e * 2 <= sc; e++) {
                            int total = a*8 + b*7 + c*6 + d*3 + e*2;
                            if (total == sc) {
                                printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                                       a, b, c, d, e);
                                found = 1;
                            }
                        }
                    }
                }
            }
        }

        if (!found) {
            printf("No combinations found for %d.\n", sc);
        }
    }

    return 0;
}