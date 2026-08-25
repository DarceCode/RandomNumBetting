#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    srand((unsigned)time(NULL));

    int min = 1, max = 10;
    int playerNum = (rand() % max) + min;
    int bankerNum = (rand() % max) + min;
    char table[32];

    /* determine actual result */
    const char *actualLower;
    if (playerNum > bankerNum) actualLower = "player";
    else if (bankerNum > playerNum) actualLower = "banker";
    else actualLower = "tie";

    /* Prompt user until a valid choice is entered (case-insensitive) */
    while (1) {
        printf("Player/Banker/Tie: ");
        if (!fgets(table, sizeof(table), stdin)) return 1;

        size_t len = strcspn(table, "\r\n");
        table[len] = '\0';

        char lower[32];
        for (size_t i = 0; i <= len; ++i) lower[i] = (char)tolower((unsigned char)table[i]);

        if (strcmp(lower, "player") == 0 || strcmp(lower, "banker") == 0 || strcmp(lower, "tie") == 0) {
            strcpy(table, lower);
            break;
        }

        printf("Invalid table. Try again.\n");
    }

     /* Ask the user for a bet amount for their chosen table */
    double bet = 0.0;
    char betbuf[64];
    while (1) {
        printf("\nEnter your bet amount (e.g. 10.50): ");
        if (!fgets(betbuf, sizeof(betbuf), stdin)) { bet = 0.0; break; }
        char *endptr = NULL;
        bet = strtod(betbuf, &endptr);
        if (endptr != betbuf && bet >= 0.0) break;
        printf("Invalid amount. Try again.\n");
    }


    /* Countdown */
    for (int i = 5; i >= 1; --i) {
        printf("%d\n", i);
        fflush(stdout);
        Sleep(1000);
    }

    printf("\nAnd the result is");
    fflush(stdout); Sleep(1000);
    printf("."); fflush(stdout); Sleep(500);
    printf("."); fflush(stdout); Sleep(500);
    printf("."); fflush(stdout); Sleep(500);
    printf("."); fflush(stdout); Sleep(500);

    printf("\nPlayer: %d\n", playerNum);
    fflush(stdout); Sleep(1000);

    printf("Banker: %d\n", bankerNum);
    fflush(stdout); Sleep(1000);

    /* Compute payout */
    printf("\nThe winner: %s\n", actualLower);
    if (strcmp(table, actualLower) == 0) {
        double payout = 0.0;
        if (strcmp(actualLower, "tie") == 0) payout = bet + (bet * 8.0);
        else payout = bet + (bet * 2.0);
        printf("You won! Bet: $%.2f, Payout: $%.2f\n", bet, payout);
    } else {
        printf("You lost. Bet lost: $%.2f\n", bet);
    }
    
    return 0;
}
