#include "banking.h"
#include <ctype.h>

void readText(const char *message, char *value, int size)
{
    int ch;

    while (1)
    {
        printf("%s", message);

        if (fgets(value, size, stdin) == NULL)
        {
            value[0] = '\0';
            return;
        }

        if (strchr(value, '\n') == NULL)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            printf("Input is too long. Try again.\n");
            continue;
        }

        value[strcspn(value, "\n")] = '\0';

        if (strlen(value) == 0)
        {
            printf("This field cannot be empty.\n");
            continue;
        }

        return;
    }
}

int readNumber(const char *message, int min, int max)
{
    char line[50];
    char extra;
    int number;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return min;

        if (sscanf(line, "%d %c", &number, &extra) == 1 &&
            number >= min && number <= max)
            return number;

        printf("Invalid choice. Enter a number between %d and %d.\n", min, max);
    }
}

double readAmount(const char *message)
{
    char line[50];
    char extra;
    double amount;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        if (sscanf(line, "%lf %c", &amount, &extra) == 1 &&
            amount > 0 && amount <= 100000000.0)
            return amount;

        printf("Enter a valid positive amount.\n");
    }
}

int readYesNo(const char *message)
{
    char answer[20];

    while (1)
    {
        readText(message, answer, sizeof(answer));

        if (answer[0] == 'y' || answer[0] == 'Y')
            return 1;

        if (answer[0] == 'n' || answer[0] == 'N')
            return 0;

        printf("Enter Y or N.\n");
    }
}

void pauseScreen(void)
{
    char line[10];
    printf("\nPress Enter to continue...");
    fgets(line, sizeof(line), stdin);
}

void getCurrentDate(char *date, int size)
{
    time_t now = time(NULL);
    struct tm *current = localtime(&now);

    if (current != NULL)
        strftime(date, size, "%d-%m-%Y %H:%M:%S", current);
    else
        snprintf(date, size, "Date unavailable");
}
