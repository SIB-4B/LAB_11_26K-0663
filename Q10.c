#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date
{
    int month;
    int year;
};

struct Medicine
{
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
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

int main()
{
    int count = 0;
    int choice;
    int i;
    struct Medicine *inv = NULL;

    inv = (struct Medicine *)malloc(1 * sizeof(struct Medicine));
    if (inv == NULL)
    {
        return 1;
    }

    do
    {
        printf("\n1. Add Medicine\n2. Remove Medicine\n3. Sell Medicine\n4. Restock Medicine\n5. Search Medicine\n6. Alerts & Expiry Check\n7. Summary & Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            char name[40];
            int dup = 0;

            printf("Medicine name: ");
            scanf(" %[^\n]", name);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(inv[i].medicineName, name))
                {
                    printf("Duplicate medicine name not allowed!\n");
                    dup = 1;
                    break;
                }
            }
            if (dup)
            {
                continue;
            }

            struct Medicine *resized = (struct Medicine *)realloc(inv, (count + 1) * sizeof(struct Medicine));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            inv = resized;

            strcpy(inv[count].medicineName, name);
            printf("Quantity available: ");
            scanf("%d", &inv[count].quantityAvailable);
            printf("Unit price: ");
            scanf("%f", &inv[count].unitPrice);
            printf("Reorder level: ");
            scanf("%d", &inv[count].reorderLevel);
            printf("Expiry month and year (MM YYYY): ");
            scanf("%d %d", &inv[count].expiry.month, &inv[count].expiry.year);
            count++;
        }
        else if (choice == 2)
        {
            char name[40];
            int idx = -1;

            printf("Enter medicine name to remove: ");
            scanf(" %[^\n]", name);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(inv[i].medicineName, name))
                {
                    idx = i;
                    break;
                }
            }

            if (idx == -1)
            {
                printf("Medicine not found.\n");
            }
            else
            {
                for (i = idx; i < count - 1; i++)
                {
                    inv[i] = inv[i + 1];
                }
                count--;
                if (count > 0)
                {
                    struct Medicine *shrunk = (struct Medicine *)realloc(inv, count * sizeof(struct Medicine));
                    if (shrunk != NULL)
                    {
                        inv = shrunk;
                    }
                }
                else
                {
                    free(inv);
                    inv = (struct Medicine *)malloc(1 * sizeof(struct Medicine));
                }
                printf("Medicine removed.\n");
            }
        }
        else if (choice == 3)
        {
            char name[40];
            int qty;
            int idx = -1;

            printf("Enter medicine name to sell: ");
            scanf(" %[^\n]", name);
            printf("Enter quantity to sell: ");
            scanf("%d", &qty);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(inv[i].medicineName, name))
                {
                    idx = i;
                    break;
                }
            }

            if (idx == -1)
            {
                printf("Medicine not found.\n");
            }
            else if (qty > inv[idx].quantityAvailable)
            {
                printf("Insufficient stock! Available: %d\n", inv[idx].quantityAvailable);
            }
            else
            {
                inv[idx].quantityAvailable -= qty;
                printf("Sold! Bill amount: Rs. %.2f\n", qty * inv[idx].unitPrice);
            }
        }
        else if (choice == 4)
        {
            char name[40];
            int qty;
            int found = 0;

            printf("Enter medicine name to restock: ");
            scanf(" %[^\n]", name);
            printf("Enter quantity to add: ");
            scanf("%d", &qty);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(inv[i].medicineName, name))
                {
                    inv[i].quantityAvailable += qty;
                    printf("Restocked! New quantity: %d\n", inv[i].quantityAvailable);
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                printf("Medicine not found.\n");
            }
        }
        else if (choice == 5)
        {
            char name[40];
            int found = 0;

            printf("Enter medicine name to search: ");
            scanf(" %[^\n]", name);

            for (i = 0; i < count; i++)
            {
                if (equalsIgnoreCase(inv[i].medicineName, name))
                {
                    printf("Name: %s | Qty: %d | Price: Rs. %.2f | Reorder: %d | Expiry: %02d/%d\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
                           inv[i].reorderLevel, inv[i].expiry.month, inv[i].expiry.year);
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                printf("Medicine not found.\n");
            }
        }
        else if (choice == 6)
        {
            int curMonth;
            int curYear;
            int curTotalMonths;

            printf("Enter current month and year (MM YYYY): ");
            scanf("%d %d", &curMonth, &curYear);
            curTotalMonths = curYear * 12 + curMonth;

            for (i = 0; i < count; i++)
            {
                int expTotalMonths = inv[i].expiry.year * 12 + inv[i].expiry.month;

                if (inv[i].quantityAvailable < inv[i].reorderLevel)
                {
                    printf("Low stock alert: %s (Qty: %d, Reorder: %d)\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].reorderLevel);
                }

                if (expTotalMonths < curTotalMonths)
                {
                    printf("Expired: %s (%02d/%d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
                else if (expTotalMonths <= curTotalMonths + 3)
                {
                    printf("Expiring within 3 months: %s (%02d/%d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
            }
        }
        else if (choice == 7)
        {
            float totalValue = 0.0f;
            float maxVal = -1.0f;
            int maxIdx = 0;

            printf("\n%-25s %-8s %-10s %-10s %-10s\n", "Medicine", "Qty", "Price", "Expiry", "Stock Val");
            printf("-------------------------------------------------------------------------\n");
            for (i = 0; i < count; i++)
            {
                float val = inv[i].quantityAvailable * inv[i].unitPrice;
                totalValue += val;
                if (val > maxVal)
                {
                    maxVal = val;
                    maxIdx = i;
                }
                printf("%-25s %-8d Rs. %-6.2f %02d/%-7d Rs. %-8.2f\n",
                       inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
                       inv[i].expiry.month, inv[i].expiry.year, val);
            }

            printf("\nTotal Inventory Value: Rs. %.2f\n", totalValue);
            if (count > 0)
            {
                printf("Highest Stock Value: %s (Rs. %.2f)\n", inv[maxIdx].medicineName, maxVal);
            }
        }
    } while (choice != 7);

    free(inv);
    return 0;
}
