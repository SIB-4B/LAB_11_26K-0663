#include <stdio.h>
#include <stdlib.h>

struct Gate
{
    int gateID;
    int entries;
    int exits;
    int isOpen;
};

int main()
{
    int gateCount;
    int maxCapacity;
    int choice;
    int i;
    int j;
    struct Gate *gates = NULL;

    printf("Enter venue maximum capacity: ");
    scanf("%d", &maxCapacity);
    printf("Enter initial number of gates: ");
    scanf("%d", &gateCount);

    gates = (struct Gate *)malloc(gateCount * sizeof(struct Gate));
    if (gates == NULL)
    {
        return 1;
    }

    for (i = 0; i < gateCount; i++)
    {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do
    {
        int totalEntries = 0;
        int totalExits = 0;
        int inside = 0;

        for (i = 0; i < gateCount; i++)
        {
            totalEntries += gates[i].entries;
            totalExits += gates[i].exits;
        }
        inside = totalEntries - totalExits;

        printf("\n1. Record Entry\n2. Record Exit\n3. Add Gate\n4. Close Gate\n5. Report (Sorted)\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            int gIdx;
            int people;
            printf("Enter Gate ID (1-%d): ", gateCount);
            scanf("%d", &gIdx);
            printf("Number of people entering: ");
            scanf("%d", &people);

            if (gIdx < 1 || gIdx > gateCount)
            {
                printf("Invalid gate.\n");
            }
            else if (gates[gIdx - 1].isOpen == 0)
            {
                printf("Gate is closed! Cannot record entries.\n");
            }
            else if (inside + people > maxCapacity)
            {
                printf("Rejected! Exceeds maximum capacity (%d).\n", maxCapacity);
            }
            else
            {
                gates[gIdx - 1].entries += people;
                inside += people;
                if (inside >= (maxCapacity * 90) / 100)
                {
                    printf("Warning: Venue has reached 90%% or more of capacity!\n");
                }
            }
        }
        else if (choice == 2)
        {
            int gIdx;
            int people;
            printf("Enter Gate ID (1-%d): ", gateCount);
            scanf("%d", &gIdx);
            printf("Number of people exiting: ");
            scanf("%d", &people);

            if (gIdx < 1 || gIdx > gateCount)
            {
                printf("Invalid gate.\n");
            }
            else if (gates[gIdx - 1].exits + people > inside)
            {
                printf("Rejected! Gate exits cannot exceed people currently inside.\n");
            }
            else
            {
                gates[gIdx - 1].exits += people;
            }
        }
        else if (choice == 3)
        {
            struct Gate *resized = (struct Gate *)realloc(gates, (gateCount + 1) * sizeof(struct Gate));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            gates = resized;
            gates[gateCount].gateID = gateCount + 1;
            gates[gateCount].entries = 0;
            gates[gateCount].exits = 0;
            gates[gateCount].isOpen = 1;
            gateCount++;
            printf("New gate added (Gate %d).\n", gateCount);
        }
        else if (choice == 4)
        {
            int gIdx;
            printf("Enter Gate ID to close: ");
            scanf("%d", &gIdx);
            if (gIdx >= 1 && gIdx <= gateCount)
            {
                gates[gIdx - 1].isOpen = 0;
                printf("Gate %d is now closed.\n", gIdx);
            }
        }
        else if (choice == 5)
        {
            struct Gate sorted[gateCount];
            struct Gate temp;
            int bestIdx = 0;

            for (i = 0; i < gateCount; i++)
            {
                sorted[i] = gates[i];
                if (gates[i].entries > gates[bestIdx].entries)
                {
                    bestIdx = i;
                }
            }

            for (i = 0; i < gateCount - 1; i++)
            {
                for (j = i + 1; j < gateCount; j++)
                {
                    if (sorted[j].entries > sorted[i].entries)
                    {
                        temp = sorted[i];
                        sorted[i] = sorted[j];
                        sorted[j] = temp;
                    }
                }
            }

            printf("\nTotal Attendees (Entries): %d\n", totalEntries);
            printf("Currently Inside: %d\n", inside);
            printf("Highest Attendance Gate: Gate %d (%d entries)\n", gates[bestIdx].gateID, gates[bestIdx].entries);

            for (i = 0; i < gateCount; i++)
            {
                float share = (totalEntries > 0) ? (sorted[i].entries * 100.0f) / totalEntries : 0.0f;
                printf("Gate %d [%s] -> Entries: %d, Exits: %d, Share: %.1f%%\n",
                       sorted[i].gateID, sorted[i].isOpen ? "OPEN" : "CLOSED",
                       sorted[i].entries, sorted[i].exits, share);
            }
        }
    } while (choice != 6);

    free(gates);
    return 0;
}