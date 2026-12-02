#include <stdio.h>

struct Device
{
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
};

void toggleDevice(struct Device *d)
{
    if (d->isOn == 1)
    {
        d->isOn = 0;
        d->level = 0;
    }
    else
    {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(struct Device *d, int newLevel)
{
    if (newLevel < 0 || newLevel > 5)
    {
        printf("Invalid level! Must be between 0 and 5.\n");
        return;
    }
    if (d->isOn == 0)
    {
        printf("Device is OFF! Turn it ON first.\n");
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(struct Device *d, float hours)
{
    if (d->isOn == 1)
    {
        return d->powerRating * hours * (d->level / 5.0f);
    }
    return 0.0f;
}

void updateHours(struct Device *d, float hours)
{
    if (d->isOn == 1)
    {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(struct Device *d)
{
    const char *typeLabel;
    if (d->deviceType == 'L' || d->deviceType == 'l')
    {
        typeLabel = "Light";
    }
    else if (d->deviceType == 'F' || d->deviceType == 'f')
    {
        typeLabel = "Fan";
    }
    else
    {
        typeLabel = "AC";
    }

    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName,
           typeLabel,
           d->isOn ? "ON" : "OFF",
           d->level,
           d->powerRating,
           d->hoursUsed);
}

void masterOff(struct Device *devices, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main()
{
    int n;
    int i;
    int onCount = 0;
    float totalPower = 0.0f;
    float maxPower = -1.0f;
    int maxPowerIdx = 0;
    int maxHoursIdx = 0;

    printf("Enter number of devices: ");
    scanf("%d", &n);

    struct Device devices[n];

    for (i = 0; i < n; i++)
    {
        struct Device *ptr = &devices[i];
        printf("\nDevice %d name: ", i + 1);
        scanf(" %[^\n]", ptr->deviceName);
        printf("Type (L=Light, F=Fan, C=AC): ");
        scanf(" %c", &ptr->deviceType);
        printf("Power rating (Watts): ");
        scanf("%f", &ptr->powerRating);
        printf("Initial state (1=ON, 0=OFF): ");
        scanf("%d", &ptr->isOn);
        printf("Level (0-5): ");
        scanf("%d", &ptr->level);
        printf("Hours used today: ");
        scanf("%f", &ptr->hoursUsed);

        if (ptr->isOn == 0)
        {
            ptr->level = 0;
        }
        else if (ptr->level < 0 || ptr->level > 5)
        {
            ptr->level = 3;
        }
    }

    if (n > 0)
    {
        int choiceIdx;
        int newLvl;
        float addHrs;

        printf("\nEnter device index (1-%d) to toggle: ", n);
        scanf("%d", &choiceIdx);
        if (choiceIdx >= 1 && choiceIdx <= n)
        {
            toggleDevice(&devices[choiceIdx - 1]);
        }

        printf("Enter device index (1-%d) to set level: ", n);
        scanf("%d", &choiceIdx);
        printf("Enter new level (0-5): ");
        scanf("%d", &newLvl);
        if (choiceIdx >= 1 && choiceIdx <= n)
        {
            setLevel(&devices[choiceIdx - 1], newLvl);
        }

        printf("Enter device index (1-%d) to add hours used: ", n);
        scanf("%d", &choiceIdx);
        printf("Enter hours to add: ");
        scanf("%f", &addHrs);
        if (choiceIdx >= 1 && choiceIdx <= n)
        {
            updateHours(&devices[choiceIdx - 1], addHrs);
        }
    }

    for (i = 0; i < n; i++)
    {
        struct Device *ptr = &devices[i];
        float usage = calculatePowerUsage(ptr, 1.0f);

        if (ptr->isOn == 1)
        {
            onCount++;
        }
        totalPower += usage;

        if (usage > maxPower)
        {
            maxPower = usage;
            maxPowerIdx = i;
        }

        if (ptr->hoursUsed > devices[maxHoursIdx].hoursUsed)
        {
            maxHoursIdx = i;
        }
    }

    printf("\nDevices ON: %d\n", onCount);
    printf("Total current power consumption: %.2f W\n", totalPower);
    if (n > 0)
    {
        printf("Highest power device: %s (%.2f W)\n", devices[maxPowerIdx].deviceName, maxPower);
        printf("Highest hours used device: %s (%.1f hrs)\n", devices[maxHoursIdx].deviceName, devices[maxHoursIdx].hoursUsed);
        if (devices[maxHoursIdx].hoursUsed > 8.0f)
        {
            printf("Warning: %s has exceeded 8 hours of usage!\n", devices[maxHoursIdx].deviceName);
        }
    }

    printf("\nDevice Statuses:\n");
    for (i = 0; i < n; i++)
    {
        printDeviceStatus(&devices[i]);
    }

    float totalEnergyCost = 0.0f;
    for (i = 0; i < n; i++)
    {
        struct Device *ptr = &devices[i];
        float kwh = (ptr->powerRating * ptr->hoursUsed) / 1000.0f;
        totalEnergyCost += kwh * 15.0f;
    }
    printf("\nTotal daily energy cost: Rs. %.2f\n", totalEnergyCost);

    masterOff(devices, n);
    printf("\nAll devices turned OFF via masterOff.\n");

    return 0;
}