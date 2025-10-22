#include <stdio.h>
#include <ctype.h>

double toC(double v, char from) {
    switch (from) {
        case 'C': return v;
        case 'F': return (v - 32.0) * 5.0 / 9.0;
        case 'K': return v - 273.15;
        default:  return v; 
    }
}

double fromC(double c, char to) {
    switch (to) {
        case 'C': return c;
        case 'F': return c * 9.0 / 5.0 + 32.0;
        case 'K': return c + 273.15;
        default:  return c; 
    }
}

const char* category_from_c(double c) {

    if (c < 0.0)       return "Freezing";
    else if (c < 10.0) return "Cold";
    else if (c < 25.0) return "Comfortable";
    else if (c < 35.0) return "Hot";
    else               return "Extreme Heat";
}

const char* advisory_from_cat(const char* cat) {

    if (cat[0] == 'F') return "Wear a heavy jacket.";
    if (cat[0] == 'C' && cat[1] == 'o') return "Wear a light jacket.";
    if (cat[0] == 'C' && cat[1] == 'o' && cat[2] == 'm') return "Enjoy the day.";
    if (cat[0] == 'H') return "Drink water and find shade.";
    return "Stay cool, avoid long sun time.";
}

int main(void) {
    double value;
    char from, to;

    printf("Enter the temperature value: ");
    if (scanf("%lf", &value) != 1) {
        printf("Invalid number.\n");
        return 1;
    }

    printf("Enter the original scale (C, F, or K): ");
    if (scanf(" %c", &from) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    from = (char)toupper((unsigned char)from);

    printf("Enter the scale to convert to (C, F, or K): ");
    if (scanf(" %c", &to) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    to = (char)toupper((unsigned char)to);

    if ((from != 'C' && from != 'F' && from != 'K') ||
        (to   != 'C' && to   != 'F' && to   != 'K')) {
        printf("Scale must be C, F, or K.\n");
        return 1;
    }
    if (from == 'K' && value < 0.0) {
        printf("Kelvin cannot be negative.\n");
        return 1;
    }

    double c = toC(value, from);
    double out = fromC(c, to);

    double c_for_cat = (to == 'C') ? out : toC(out, to);
    const char* cat = category_from_c(c_for_cat);
    const char* tip = advisory_from_cat(cat);

    printf("Converted temperature: %.2f %c\n", out, to);
    printf("Temperature category: %s\n", cat);
    printf("Weather advisory: %s\n", tip);

    return 0;
}
