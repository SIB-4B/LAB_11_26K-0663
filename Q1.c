#include <stdio.h>
#include <string.h>

struct LoyaltyCard
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
};

void printCard(struct LoyaltyCard c)
{
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(struct LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main()
{
    struct LoyaltyCard card1;
    struct LoyaltyCard card2;
    int extraCups1;
    int extraCups2;
    float price1;
    float price2;
    int bonus1;
    int bonus2;

    printf("Enter details for Card 1:\n");
    printf("Name: ");
    scanf(" %[^\n]", card1.customerName);
    printf("Card Number: ");
    scanf("%d", &card1.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &card1.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &card1.totalSpent);

    printf("\nEnter details for Card 2:\n");
    printf("Name: ");
    scanf(" %[^\n]", card2.customerName);
    printf("Card Number: ");
    scanf("%d", &card2.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &card2.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &card2.totalSpent);

    printf("\n");
    if (card1.cupsBought > card2.cupsBought)
    {
        printf("%s has bought more cups.\n", card1.customerName);
    }
    else if (card2.cupsBought > card1.cupsBought)
    {
        printf("%s has bought more cups.\n", card2.customerName);
    }
    else
    {
        printf("Both customers have bought the same number of cups.\n");
    }

    printf("\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    printf("\n");
    if (card1.cupsBought > 0)
    {
        printf("Average spent per cup for %s: Rs. %.2f\n", card1.customerName, card1.totalSpent / card1.cupsBought);
    }
    if (card2.cupsBought > 0)
    {
        printf("Average spent per cup for %s: Rs. %.2f\n", card2.customerName, card2.totalSpent / card2.cupsBought);
    }

    int tierCode1;
    if (card1.cupsBought < 10)
    {
        tierCode1 = 1;
    }
    else if (card1.cupsBought <= 24)
    {
        tierCode1 = 2;
    }
    else if (card1.cupsBought <= 49)
    {
        tierCode1 = 3;
    }
    else
    {
        tierCode1 = 4;
    }

    printf("%s Tier: ", card1.customerName);
    switch (tierCode1)
    {
        case 1:
            printf("Bronze\n");
            break;
        case 2:
            printf("Silver\n");
            break;
        case 3:
            printf("Gold\n");
            break;
        case 4:
            printf("Platinum\n");
            break;
    }

    int tierCode2;
    if (card2.cupsBought < 10)
    {
        tierCode2 = 1;
    }
    else if (card2.cupsBought <= 24)
    {
        tierCode2 = 2;
    }
    else if (card2.cupsBought <= 49)
    {
        tierCode2 = 3;
    }
    else
    {
        tierCode2 = 4;
    }

    printf("%s Tier: ", card2.customerName);
    switch (tierCode2)
    {
        case 1:
            printf("Bronze\n");
            break;
        case 2:
            printf("Silver\n");
            break;
        case 3:
            printf("Gold\n");
            break;
        case 4:
            printf("Platinum\n");
            break;
    }

    printf("\nAdd cups to %s: ", card1.customerName);
    scanf("%d", &extraCups1);
    printf("Price per cup: ");
    scanf("%f", &price1);
    addCups(&card1, extraCups1, price1);

    printf("Add cups to %s: ", card2.customerName);
    scanf("%d", &extraCups2);
    printf("Price per cup: ");
    scanf("%f", &price2);
    addCups(&card2, extraCups2, price2);

    bonus1 = 0;
    while (card1.cupsBought / 10 > bonus1)
    {
        card1.cupsBought += 1;
        bonus1++;
    }

    bonus2 = 0;
    while (card2.cupsBought / 10 > bonus2)
    {
        card2.cupsBought += 1;
        bonus2++;
    }

    printf("\nAfter bonus cups update:\n\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    return 0;
}