#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat
{
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

int isValidRoll(const char *roll)
{
    int len = strlen(roll);
    int i;
    if (len < 6 || len > 12)
    {
        return 0;
    }
    for (i = 0; i < len; i++)
    {
        if (!isalnum((unsigned char)roll[i]))
        {
            return 0;
        }
    }
    return 1;
}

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

void assignSeats(struct Seat *seats, int count, int hallCapacity)
{
    int i;
    int j;
    struct Seat temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            if (strcmp(seats[i].rollNumber, seats[j].rollNumber) > 0)
            {
                temp = seats[i];
                seats[i] = seats[j];
                seats[j] = temp;
            }
        }
    }

    for (i = 0; i < count; i++)
    {
        int hall = (i / hallCapacity) + 1;
        int seatInHall = (i % hallCapacity) + 1;
        seats[i].hallNumber = hall;
        sprintf(seats[i].seatNumber, "H%d-S%02d", hall, seatInHall);
    }
}

int main()
{
    int count = 0;
    int hallCapacity;
    int choice;
    int i;
    struct Seat *seats = NULL;

    printf("Enter hall capacity: ");
    scanf("%d", &hallCapacity);

    seats = (struct Seat *)malloc(1 * sizeof(struct Seat));
    if (seats == NULL)
    {
        return 1;
    }

    do
    {
        printf("\n1. Add Student\n2. Remove Student\n3. Search by Roll\n4. Display Seating Plan\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            char tempName[100];
            char tempRoll[20];
            int duplicate = 0;

            printf("Enter student name: ");
            scanf(" %[^\n]", tempName);

            do
            {
                duplicate = 0;
                printf("Enter roll number: ");
                scanf(" %s", tempRoll);

                if (!isValidRoll(tempRoll))
                {
                    printf("Invalid roll number! Must be 6-12 alphanumeric chars.\n");
                    duplicate = 1;
                    continue;
                }

                for (i = 0; i < count; i++)
                {
                    if (equalsIgnoreCase(seats[i].rollNumber, tempRoll))
                    {
                        printf("Duplicate roll number!\n");
                        duplicate = 1;
                        break;
                    }
                }
            } while (duplicate);

            struct Seat *resized = (struct Seat *)realloc(seats, (count + 1) * sizeof(struct Seat));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            seats = resized;

            seats[count].studentName = (char *)malloc(strlen(tempName) + 1);
            if (seats[count].studentName == NULL)
            {
                printf("Name allocation failed!\n");
                break;
            }
            strcpy(seats[count].studentName, tempName);
            strcpy(seats[count].rollNumber, tempRoll);
            count++;

            assignSeats(seats, count, hallCapacity);
        }
        else if (choice == 2)
        {
            char targetRoll[20];
            int foundIdx = -1;

            printf("Enter roll number to remove: ");
            scanf(" %s", targetRoll);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(seats[i].rollNumber, targetRoll))
                {
                    foundIdx = i;
                    break;
                }
            }

            if (foundIdx == -1)
            {
                printf("Student not found.\n");
            }
            else
            {
                free(seats[foundIdx].studentName);
                for (i = foundIdx; i < count - 1; i++)
                {
                    seats[i] = seats[i + 1];
                }
                count--;

                if (count > 0)
                {
                    struct Seat *shrunk = (struct Seat *)realloc(seats, count * sizeof(struct Seat));
                    if (shrunk != NULL)
                    {
                        seats = shrunk;
                    }
                    assignSeats(seats, count, hallCapacity);
                }
                else
                {
                    free(seats);
                    seats = (struct Seat *)malloc(1 * sizeof(struct Seat));
                }
                printf("Student removed.\n");
            }
        }
        else if (choice == 3)
        {
            char searchRoll[20];
            int found = 0;

            printf("Enter roll number to search: ");
            scanf(" %s", searchRoll);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(seats[i].rollNumber, searchRoll))
                {
                    printf("Found: %s | Roll: %s | Hall: %d | Seat: %s\n",
                           seats[i].studentName, seats[i].rollNumber, seats[i].hallNumber, seats[i].seatNumber);
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                printf("Student not found.\n");
            }
        }
        else if (choice == 4)
        {
            int maxHall = 0;
            int h;

            for (i = 0; i < count; i++)
            {
                if (seats[i].hallNumber > maxHall)
                {
                    maxHall = seats[i].hallNumber;
                }
            }

            for (h = 1; h <= maxHall; h++)
            {
                printf("\n--- Hall %d ---\n", h);
                for (i = 0; i < count; i++)
                {
                    if (seats[i].hallNumber == h)
                    {
                        printf("Seat: %-8s | Roll: %-14s | Name: %s\n",
                               seats[i].seatNumber, seats[i].rollNumber, seats[i].studentName);
                    }
                }
            }
        }
    } while (choice != 5);

    for (i = 0; i < count; i++)
    {
        free(seats[i].studentName);
    }
    free(seats);

    return 0;
}