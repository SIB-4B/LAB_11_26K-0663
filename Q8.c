#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Rental
{
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
};

int main()
{
    int count = 0;
    int econStock;
    int sedanStock;
    int luxStock;
    int choice;
    int i;
    struct Rental *rentals = NULL;

    printf("Enter available fleet (Economy Sedan Luxury): ");
    scanf("%d %d %d", &econStock, &sedanStock, &luxStock);

    do
    {
        printf("\n1. New Rental\n2. Daily Summary & Invoices\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            struct Rental temp;
            char t;
            char u;
            float baseRate = 0.0f;
            float subtotal = 0.0f;
            float discount = 0.0f;
            float afterDiscount = 0.0f;
            float tax = 0.0f;

            printf("Customer name: ");
            scanf(" %[^\n]", temp.customerName);
            printf("Car type (E=Economy, S=Sedan, L=Luxury): ");
            scanf(" %c", &t);
            t = toupper((unsigned char)t);

            if (t == 'E')
            {
                if (econStock <= 0)
                {
                    printf("No Economy car available!\n");
                    continue;
                }
                econStock--;
            }
            else if (t == 'S')
            {
                if (sedanStock <= 0)
                {
                    printf("No Sedan car available!\n");
                    continue;
                }
                sedanStock--;
            }
            else if (t == 'L')
            {
                if (luxStock <= 0)
                {
                    printf("No Luxury car available!\n");
                    continue;
                }
                luxStock--;
            }
            else
            {
                printf("Invalid car type!\n");
                continue;
            }

            printf("Duration: ");
            scanf("%d", &temp.duration);
            printf("Unit (H=Hours, D=Days): ");
            scanf(" %c", &u);
            u = toupper((unsigned char)u);

            temp.carType = t;
            temp.unit = u;

            if (u == 'H')
            {
                if (t == 'E') baseRate = 500.0f;
                else if (t == 'S') baseRate = 800.0f;
                else baseRate = 1500.0f;
                subtotal = temp.duration * baseRate;
            }
            else
            {
                if (t == 'E') baseRate = 8000.0f;
                else if (t == 'S') baseRate = 12000.0f;
                else baseRate = 22000.0f;
                subtotal = temp.duration * baseRate;
            }

            float daysEquivalent = (u == 'D') ? (float)temp.duration : (temp.duration / 24.0f);
            if (daysEquivalent > 7.0f)
            {
                discount = subtotal * 0.10f;
            }
            else if (daysEquivalent > 3.0f)
            {
                discount = subtotal * 0.05f;
            }

            afterDiscount = subtotal - discount;
            tax = afterDiscount * 0.16f;
            temp.totalCost = afterDiscount + tax;

            struct Rental *resized = (struct Rental *)realloc(rentals, (count + 1) * sizeof(struct Rental));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            rentals = resized;
            rentals[count] = temp;
            count++;
        }
        else if (choice == 2)
        {
            int totalHours = 0;
            int maxHours = -1;
            int maxIdx = 0;
            float totalRevenue = 0.0f;
            float econRev = 0.0f;
            float sedanRev = 0.0f;
            float luxRev = 0.0f;

            for (i = 0; i < count; i++)
            {
                struct Rental *p = rentals + i;
                int hrs = (p->unit == 'D') ? (p->duration * 24) : p->duration;
                totalHours += hrs;

                if (hrs > maxHours)
                {
                    maxHours = hrs;
                    maxIdx = i;
                }

                totalRevenue += p->totalCost;
                if (p->carType == 'E') econRev += p->totalCost;
                else if (p->carType == 'S') sedanRev += p->totalCost;
                else if (p->carType == 'L') luxRev += p->totalCost;

                float rate;
                float sub;
                float disc = 0.0f;
                float afterDisc;
                float tx;
                float dEq = (p->unit == 'D') ? (float)p->duration : (p->duration / 24.0f);

                if (p->unit == 'H')
                {
                    rate = (p->carType == 'E') ? 500.0f : (p->carType == 'S') ? 800.0f : 1500.0f;
                }
                else
                {
                    rate = (p->carType == 'E') ? 8000.0f : (p->carType == 'S') ? 12000.0f : 22000.0f;
                }
                sub = p->duration * rate;
                if (dEq > 7.0f) disc = sub * 0.10f;
                else if (dEq > 3.0f) disc = sub * 0.05f;
                afterDisc = sub - disc;
                tx = afterDisc * 0.16f;

                printf("\nInvoice -> %s | Car: %c | Duration: %d%c | Rate: %.2f | Disc: %.2f | Tax: %.2f | Total: Rs. %.2f\n",
                       p->customerName, p->carType, p->duration, p->unit, rate, disc, tx, p->totalCost);
            }

            if (count > 0)
            {
                printf("\nTotal Rental Time: %d hours\n", totalHours);
                printf("Average Rental Duration: %.2f hours\n", (float)totalHours / count);
                printf("Highest Duration: %s (%d hours)\n", rentals[maxIdx].customerName, maxHours);
                printf("Total Revenue: Rs. %.2f\n", totalRevenue);
                printf("Economy Revenue: Rs. %.2f | Sedan Revenue: Rs. %.2f | Luxury Revenue: Rs. %.2f\n",
                       econRev, sedanRev, luxRev);
            }
        }
    } while (choice != 3);

    free(rentals);
    return 0;
}