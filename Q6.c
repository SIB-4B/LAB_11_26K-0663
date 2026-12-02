#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Reading
{
    int hour;
    int minute;
    float temperature;
};

int main()
{
    int count = 0;
    float highAlert;
    float lowAlert;
    int choice;
    int i;
    struct Reading *readings = NULL;

    printf("Enter high alert threshold (C): ");
    scanf("%f", &highAlert);
    printf("Enter low alert threshold (C): ");
    scanf("%f", &lowAlert);

    readings = (struct Reading *)malloc(1 * sizeof(struct Reading));
    if (readings == NULL)
    {
        return 1;
    }

    do
    {
        printf("\n1. Add Reading\n2. Delete Reading\n3. Summary Report\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            struct Reading temp;
            printf("Enter hour (0-23) and minute (0-59): ");
            scanf("%d %d", &temp.hour, &temp.minute);
            printf("Enter temperature (C): ");
            scanf("%f", &temp.temperature);

            if (temp.hour < 0 || temp.hour > 23 || temp.minute < 0 || temp.minute > 59)
            {
                printf("Invalid time!\n");
                continue;
            }

            if (count > 0)
            {
                int prevMins = readings[count - 1].hour * 60 + readings[count - 1].minute;
                int currMins = temp.hour * 60 + temp.minute;
                if (currMins < prevMins)
                {
                    printf("Rejected: time is earlier than previous reading.\n");
                    continue;
                }
            }

            struct Reading *resized = (struct Reading *)realloc(readings, (count + 1) * sizeof(struct Reading));
            if (resized == NULL)
            {
                printf("Memory reallocation failed!\n");
                break;
            }
            readings = resized;
            readings[count] = temp;
            count++;
        }
        else if (choice == 2)
        {
            int idx;
            printf("Enter reading index to delete (1-%d): ", count);
            scanf("%d", &idx);
            if (idx < 1 || idx > count)
            {
                printf("Invalid index.\n");
            }
            else
            {
                for (i = idx - 1; i < count - 1; i++)
                {
                    readings[i] = readings[i + 1];
                }
                count--;
                if (count > 0)
                {
                    struct Reading *shrunk = (struct Reading *)realloc(readings, count * sizeof(struct Reading));
                    if (shrunk != NULL)
                    {
                        readings = shrunk;
                    }
                }
                else
                {
                    free(readings);
                    readings = (struct Reading *)malloc(1 * sizeof(struct Reading));
                }
                printf("Reading deleted.\n");
            }
        }
        else if (choice == 3)
        {
            if (count == 0)
            {
                printf("No readings recorded.\n");
                continue;
            }

            float maxTemp = readings[0].temperature;
            float minTemp = readings[0].temperature;
            int maxIdx = 0;
            int minIdx = 0;
            float sumTemp = 0.0f;
            int highCount = 0;
            int lowCount = 0;
            int currentStreak = 0;
            int maxStreak = 0;

            printf("\nAll Readings:\n");
            for (i = 0; i < count; i++)
            {
                printf("%d. %02d:%02d -> %.2f C\n", i + 1, readings[i].hour, readings[i].minute, readings[i].temperature);

                sumTemp += readings[i].temperature;

                if (readings[i].temperature > maxTemp)
                {
                    maxTemp = readings[i].temperature;
                    maxIdx = i;
                }
                if (readings[i].temperature < minTemp)
                {
                    minTemp = readings[i].temperature;
                    minIdx = i;
                }

                if (readings[i].temperature > highAlert)
                {
                    highCount++;
                    currentStreak++;
                    if (currentStreak > maxStreak)
                    {
                        maxStreak = currentStreak;
                    }
                }
                else
                {
                    currentStreak = 0;
                }

                if (readings[i].temperature < lowAlert)
                {
                    lowCount++;
                }

                if (i > 0)
                {
                    float diff = readings[i].temperature - readings[i - 1].temperature;
                    if (diff < 0)
                    {
                        diff = -diff;
                    }
                    if (diff > 5.0f)
                    {
                        printf("Sudden change (>5 C) between reading %d and %d: %.2f C\n", i, i + 1, diff);
                    }
                }
            }

            printf("\nHighest Temp: %.2f C at %02d:%02d\n", maxTemp, readings[maxIdx].hour, readings[maxIdx].minute);
            printf("Lowest Temp : %.2f C at %02d:%02d\n", minTemp, readings[minIdx].hour, readings[minIdx].minute);
            printf("Average Temp: %.2f C\n", sumTemp / count);
            printf("Temp Range  : %.2f C\n", maxTemp - minTemp);
            printf("High Alerts : %d\n", highCount);
            printf("Low Alerts  : %d\n", lowCount);
            printf("Longest continuous high alert streak: %d readings\n", maxStreak);
        }
    } while (choice != 4);

    free(readings);
    return 0;
}