#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date
{
    int day;
    int month;
    int year;
};

struct Checkout
{
    char bookTitle[60];
    char memberID[10];
    struct Date checkoutTime;
    int returnDueDays;
    struct Date dueDate;
};

int isLeapYear(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
    {
        return 1;
    }
    return 0;
}

int daysInMonth(int month, int year)
{
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
    {
        return 31;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        return 30;
    }
    if (month == 2)
    {
        return isLeapYear(year) ? 29 : 28;
    }
    return 30;
}

void calculateDueDate(struct Checkout *c)
{
    int d = c->checkoutTime.day;
    int m = c->checkoutTime.month;
    int y = c->checkoutTime.year;
    int remaining = c->returnDueDays;

    while (remaining > 0)
    {
        int dim = daysInMonth(m, y);
        d++;
        if (d > dim)
        {
            d = 1;
            m++;
            if (m > 12)
            {
                m = 1;
                y++;
            }
        }
        remaining--;
    }

    c->dueDate.day = d;
    c->dueDate.month = m;
    c->dueDate.year = y;
}

long toDays(struct Date dt)
{
    long total = dt.year * 365L + dt.day;
    int m;
    for (m = 1; m < dt.month; m++)
    {
        total += daysInMonth(m, dt.year);
    }
    total += (dt.year / 4) - (dt.year / 100) + (dt.year / 400);
    return total;
}

int main()
{
    int count = 0;
    int choice;
    int i;
    struct Checkout *records = NULL;

    records = (struct Checkout *)malloc(1 * sizeof(struct Checkout));
    if (records == NULL)
    {
        return 1;
    }

    do
    {
        printf("\n1. Checkout Book\n2. Return Book\n3. Check Overdue & Fines\n4. Member Counts & Table\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            char memID[10];
            int memberBooks = 0;

            printf("Enter Member ID: ");
            scanf(" %s", memID);

            for (i = 0; i < count; i++)
            {
                if (strcmp(records[i].memberID, memID) == 0)
                {
                    memberBooks++;
                }
            }

            if (memberBooks >= 3)
            {
                printf("Error: Member already has 3 books checked out.\n");
                continue;
            }

            struct Checkout *resized = (struct Checkout *)realloc(records, (count + 1) * sizeof(struct Checkout));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            records = resized;

            strcpy(records[count].memberID, memID);
            printf("Enter Book Title: ");
            scanf(" %[^\n]", records[count].bookTitle);
            printf("Enter Checkout Date (DD MM YYYY): ");
            scanf("%d %d %d", &records[count].checkoutTime.day, &records[count].checkoutTime.month, &records[count].checkoutTime.year);
            printf("Enter return due days: ");
            scanf("%d", &records[count].returnDueDays);

            calculateDueDate(&records[count]);
            count++;
        }
        else if (choice == 2)
        {
            char title[60];
            int idx = -1;

            printf("Enter book title to return: ");
            scanf(" %[^\n]", title);

            for (i = 0; i < count; i++)
            {
                if (strcmp(records[i].bookTitle, title) == 0)
                {
                    idx = i;
                    break;
                }
            }

            if (idx == -1)
            {
                printf("Checkout record not found.\n");
            }
            else
            {
                for (i = idx; i < count - 1; i++)
                {
                    records[i] = records[i + 1];
                }
                count--;
                if (count > 0)
                {
                    struct Checkout *shrunk = (struct Checkout *)realloc(records, count * sizeof(struct Checkout));
                    if (shrunk != NULL)
                    {
                        records = shrunk;
                    }
                }
                else
                {
                    free(records);
                    records = (struct Checkout *)malloc(1 * sizeof(struct Checkout));
                }
                printf("Book returned.\n");
            }
        }
        else if (choice == 3)
        {
            struct Date today;
            long todayDays;

            printf("Enter today's date (DD MM YYYY): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            todayDays = toDays(today);

            for (i = 0; i < count; i++)
            {
                long dueDays = toDays(records[i].dueDate);
                if (todayDays > dueDays)
                {
                    long lateDays = todayDays - dueDays;
                    printf("Overdue: %s (Member %s) -> %ld days late, Fine: Rs. %ld\n",
                           records[i].bookTitle, records[i].memberID, lateDays, lateDays * 20L);
                }
            }
        }
        else if (choice == 4)
        {
            int j;
            printf("\nMember Checkout Counts:\n");
            for (i = 0; i < count; i++)
            {
                int alreadyPrinted = 0;
                int cCount = 0;
                for (j = 0; j < i; j++)
                {
                    if (strcmp(records[i].memberID, records[j].memberID) == 0)
                    {
                        alreadyPrinted = 1;
                        break;
                    }
                }
                if (!alreadyPrinted)
                {
                    for (j = 0; j < count; j++)
                    {
                        if (strcmp(records[i].memberID, records[j].memberID) == 0)
                        {
                            cCount++;
                        }
                    }
                    printf("Member %s: %d book(s)\n", records[i].memberID, cCount);
                }
            }

            printf("\n%-25s %-10s %-12s %-12s\n", "Book Title", "Member", "Checkout", "Due Date");
            printf("-----------------------------------------------------------------\n");
            for (i = 0; i < count; i++)
            {
                printf("%-25s %-10s %02d/%02d/%04d   %02d/%02d/%04d\n",
                       records[i].bookTitle, records[i].memberID,
                       records[i].checkoutTime.day, records[i].checkoutTime.month, records[i].checkoutTime.year,
                       records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year);
            }
        }
    } while (choice != 5);

    free(records);
    return 0;
}