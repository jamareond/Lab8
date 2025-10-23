#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(void) {
    double v;      // input temperature value
    char s, t;     // source scale and target scale (C/F/K)

    printf("Enter the temperature value: ");
    if (scanf("%lf", &v) != 1) {
        printf("Invalid temperature.\n");
        return 1;
    }

    printf("Enter the original scale (C, F, or K): ");
    if (scanf(" %c", &s) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    s = (char)toupper((unsigned char)s);

    printf("Enter the scale to convert to (C, F, or K): ");
    if (scanf(" %c", &t) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    t = (char)toupper((unsigned char)t);

    if (!((s=='C'||s=='F'||s=='K') && (t=='C'||t=='F'||t=='K'))) {
        printf("Scale must be one of C, F, or K.\n");
        return 1;
    }

    // sanity checks for absolute zero (on the *input* value)
    if ((s=='K' && v < 0.0) ||
        (s=='C' && v < -273.15) ||
        (s=='F' && v < -459.67)) {
        printf("Invalid temperature: below absolute zero.\n");
        return 1;
    }

    // convert input → Celsius
    double c;
    if (s == 'C') c = v;
    else if (s == 'F') c = (v - 32.0) * 5.0 / 9.0;
    else c = v - 273.15; // K

    // Celsius → target
    double out;
    if (t == 'C') out = c;
    else if (t == 'F') out = c * 9.0 / 5.0 + 32.0;
    else out = c + 273.15; // K

    printf("Converted temperature: %.2f %c\n", out, t);

    // categorize using Celsius (I’ll express out in C to be consistent)
    double c4cat = (t=='C') ? out : (t=='F' ? (out - 32.0) * 5.0/9.0 : out - 273.15);

    const char *cat;
    if (c4cat < 0.0)          cat = "Freezing";
    else if (c4cat < 10.0)    cat = "Cold";
    else if (c4cat < 25.0)    cat = "Comfortable";
    else if (c4cat < 35.0)    cat = "Hot";
    else                      cat = "Extreme Heat";

    // quick plain-english line (not overthinking it)
    const char *adv;
    if (strcmp(cat, "Freezing") == 0)       adv = "Wear a heavy coat.";
    else if (strcmp(cat, "Cold") == 0)      adv = "Grab a jacket.";
    else if (strcmp(cat, "Comfortable")==0) adv = "Looks nice outside.";
    else if (strcmp(cat, "Hot") == 0)       adv = "Drink water / find shade.";
    else                                     adv = "Limit time outdoors; hydrate.";

    printf("Temperature category: %s\n", cat);
    printf("Weather advisory: %s\n", adv);

    return 0;
}