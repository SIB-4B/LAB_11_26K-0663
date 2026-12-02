#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Character
{
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
};

int equalsIgnoreCase(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
        {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void printRoster(struct Character *arr, int n)
{
    int i;
    printf("\n%-20s %-7s %-6s %-6s %-6s %-6s %-12s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        printf("%-20s %-7c %-6d %-6d %-6d %-6d %-12.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(struct Character *c)
{
    printf("\n============================\n");
    printf("   CHARACTER STAT CARD\n");
    printf("============================\n");
    printf("Name        : %s\n", c->name);
    printf("Class       : %c\n", c->classType);
    printf("Health      : %d\n", c->health);
    printf("Attack      : %d\n", c->attack);
    printf("Defense     : %d\n", c->defense);
    printf("Speed       : %d\n", c->speed);
    printf("Power Score : %.2f\n", c->powerScore);
    printf("============================\n");
}

int main()
{
    int n;
    int i;
    int j;
    int isDuplicate;
    int topIndex;
    int warriors = 0;
    int mages = 0;
    int archers = 0;

    printf("Enter number of characters: ");
    scanf("%d", &n);

    struct Character roster[n];

    for (i = 0; i < n; i++)
    {
        do
        {
            isDuplicate = 0;
            printf("\nEnter character %d name: ", i + 1);
            scanf(" %[^\n]", roster[i].name);

            for (j = 0; j < i; j++)
            {
                if (equalsIgnoreCase(roster[i].name, roster[j].name))
                {
                    printf("Duplicate name not allowed. Enter again.\n");
                    isDuplicate = 1;
                    break;
                }
            }
        } while (isDuplicate);

        printf("Enter class (W/M/A): ");
        scanf(" %c", &roster[i].classType);

        while (roster[i].health < 100 || roster[i].health > 1000)
        {
            printf("Enter health (100-1000): ");
            scanf("%d", &roster[i].health);
        }

        while (roster[i].attack < 10 || roster[i].attack > 100)
        {
            printf("Enter attack (10-100): ");
            scanf("%d", &roster[i].attack);
        }

        while (roster[i].defense < 10 || roster[i].defense > 100)
        {
            printf("Enter defense (10-100): ");
            scanf("%d", &roster[i].defense);
        }

        while (roster[i].speed < 10 || roster[i].speed > 100)
        {
            printf("Enter speed (10-100): ");
            scanf("%d", &roster[i].speed);
        }
    }

    for (i = 0; i < n; i++)
    {
        roster[i].powerScore = (roster[i].health * 0.3f) +
                               (roster[i].attack * 0.3f) +
                               (roster[i].defense * 0.2f) +
                               (roster[i].speed * 0.2f);
    }

    topIndex = 0;
    i = 1;
    while (i < n)
    {
        if (roster[i].powerScore > roster[topIndex].powerScore)
        {
            topIndex = i;
        }
        i++;
    }

    printf("\nHighest Power Score: %s (%.2f)\n", roster[topIndex].name, roster[topIndex].powerScore);

    for (i = 0; i < n; i++)
    {
        if (roster[i].classType == 'W' || roster[i].classType == 'w')
        {
            warriors++;
        }
        else if (roster[i].classType == 'M' || roster[i].classType == 'm')
        {
            mages++;
        }
        else if (roster[i].classType == 'A' || roster[i].classType == 'a')
        {
            archers++;
        }
    }

    printf("\nClass Counts -> Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

    printf("\n");
    for (i = 0; i < n; i++)
    {
        if (roster[i].powerScore > 700.0f && roster[i].attack > 80)
        {
            printf("Warning: %s is overpowered! (Score: %.2f, Attack: %d)\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);
        }
    }

    printRoster(roster, n);
    printCharacterCard(&roster[topIndex]);

    return 0;
}