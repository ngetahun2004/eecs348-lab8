#include <stdio.h>

void list_combos(int s) {
    int found = 0;
    for (int td2 = 0; td2 <= s / 8; td2++) {                  
        for (int tdfg = 0; tdfg <= (s - 8*td2) / 7; tdfg++) { 
            for (int td = 0; td <= (s - 8*td2 - 7*tdfg) / 6; td++) { 
                for (int fg = 0; fg <= (s - 8*td2 - 7*tdfg - 6*td) / 3; fg++) { 
                    int used = 8*td2 + 7*tdfg + 6*td + 3*fg;
                    int left = s - used;
                    if (left >= 0 && left % 2 == 0) { 
                        int saf = left / 2;
                        printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                               td2, tdfg, td, fg, saf);
                        found = 1;
                    }
                }
            }
        }
    }
    if (!found) {
        printf("No combinations for that score.\n");
    }
}

int main(void) {
    int score;
    while (1) {
        printf("Enter the NFL score (Enter 1 to stop): ");
        if (scanf("%d", &score) != 1) {
            
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input. Try an integer.\n");
            continue;
        }
        if (score == 1) {
           
            break;
        }
        if (score < 2) {
            
            printf("Invalid score. Enter >= 2 or 1 to stop.\n");
            continue;
        }
        printf("Possible combinations of scoring plays if a team’s score is %d:\n", score);
        list_combos(score);
    }
    return 0;
}
