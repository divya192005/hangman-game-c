#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD 30
#define MAX_CAT 50
#define MAX_HINT 120
#define MAX_EXP 300
#define MAX_LINES 100

/* ---------- Utility ---------- */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void trim(char *str) {
    int len = strlen(str);
    while (len > 0 &&
          (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == ' ')) {
        str[len - 1] = '\0';
        len--;
    }
}

/* ---------- Hangman Drawing ---------- */
void drawHangman(int m) {
    printf("\n   _______\n");
    printf("  |       |\n");

    if (m >= 1) printf("  |       O\n");
    else        printf("  |\n");

    if (m == 2)      printf("  |       |\n");
    else if (m == 3) printf("  |      /|\n");
    else if (m >= 4) printf("  |      /|\\\n");
    else             printf("  |\n");

    if (m == 5)      printf("  |      /\n");
    else if (m >= 6) printf("  |      / \\\n");
    else             printf("  |\n");

    printf("  |\n__|__\n");
}

/* ---------- Safe Line Parser ---------- */
int parseLine(char *line, char *word, char *cat, char *hint, char *exp) {
    char *token;

    token = strtok(line, "|");
    if (!token) return 0;
    strcpy(word, token);

    token = strtok(NULL, "|");
    if (!token) return 0;
    strcpy(cat, token);

    token = strtok(NULL, "|");
    if (!token) return 0;
    strcpy(hint, token);

    token = strtok(NULL, "\n");
    if (!token) return 0;
    strcpy(exp, token);

    trim(word);
    trim(cat);
    trim(hint);
    trim(exp);

    return 1;
}

/* ---------- Load Random Word (SAFE) ---------- */
void loadWord(char *word, char *cat, char *hint, char *exp) {
    FILE *fp = fopen("words.txt", "r");
    if (!fp) {
        printf("Error: words.txt not found\n");
        exit(1);
    }

    char lines[MAX_LINES][500];
    int count = 0;

    while (fgets(lines[count], sizeof(lines[count]), fp)) {
        if (strchr(lines[count], '|')) {
            count++;
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("Error: No valid words found\n");
        exit(1);
    }

    srand(time(NULL));
    int pick = rand() % count;

    if (!parseLine(lines[pick], word, cat, hint, exp)) {
        printf("Error: Invalid line format\n");
        exit(1);
    }
}

/* ---------- Game Helpers ---------- */
int checkGuess(char *secret, char *display, char g) {
    int found = 0;
    for (int i = 0; secret[i]; i++) {
        if (secret[i] == g) {
            display[i] = g;
            found = 1;
        }
    }
    return found;
}

void printUsedLetters(int guessed[]) {
    printf("\nUsed Letters: ");
    for (int i = 0; i < 26; i++) {
        if (guessed[i])
            printf("%c ", i + 'A');
    }
    printf("\n");
}

/* ---------- MAIN ---------- */
int main() {
    char playAgain;

    do {
        char secret[MAX_WORD], category[MAX_CAT], hint[MAX_HINT], explanation[MAX_EXP];
        char display[MAX_WORD];
        int guessed[26] = {0};

        int mistakes = 0, maxMistakes = 6;
        char guess;
        int level, revealFirst = 0, revealLast = 0;

        loadWord(secret, category, hint, explanation);
        int len = strlen(secret);

        printf("\nChoose Level:\n1. Easy\n2. Medium\n3. Hard\n");
        scanf("%d", &level);

        if (level == 1) { revealFirst = 1; revealLast = 1; }
        else if (level == 2) { revealFirst = 1; }

        for (int i = 0; i < len; i++) {
            if ((revealFirst && i == 0) || (revealLast && i == len - 1))
                display[i] = secret[i];
            else
                display[i] = '_';
        }
        display[len] = '\0';

        time_t startTime = time(NULL);

        while (mistakes < maxMistakes) {
            clearScreen();

            printf("Category: %s\n", category);
            printf("Hint: %s\n", hint);

            drawHangman(mistakes);

            printf("\nWORD: ");
            for (int i = 0; i < len; i++)
                printf("%c ", display[i]);

            printUsedLetters(guessed);

            printf("\nEnter a letter: ");
            scanf(" %c", &guess);
            guess = toupper(guess);

            if (guess < 'A' || guess > 'Z') continue;
            if (guessed[guess - 'A']) continue;

            guessed[guess - 'A'] = 1;

            if (!checkGuess(secret, display, guess))
                mistakes++;

            if (strcmp(secret, display) == 0)
                break;
        }

        time_t endTime = time(NULL);

        clearScreen();
        drawHangman(mistakes);

        if (strcmp(secret, display) == 0)
            printf("\n🎉 YOU WON!\n");
        else
            printf("\n❌ YOU LOST!\n");

        printf("\nWord: %s\n", secret);
        printf("\nExplanation:\n%s\n", explanation);
        printf("\nTime Taken: %ld seconds\n", endTime - startTime);

        printf("\nPlay again? (Y/N): ");
        scanf(" %c", &playAgain);
        playAgain = toupper(playAgain);

    } while (playAgain == 'Y');

    printf("\nThanks for playing! 👋\n");
    return 0;
}
