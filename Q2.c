#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Address
{
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp
{
    int hour;
    int minute;
    int second;
};

struct PizzaOrder
{
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("\n%-20s | %-20s | %-20s\n", "Field", "Order 1", "Order 2");
    printf("--------------------------------------------------------------------\n");
    printf("%-20s | %-20d | %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-20s | %-20s | %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-20s | %-20s | %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-20s | %-20s | %-20s\n", "City", a->address.city, b->address.city);
    printf("%-20s | %-20s | %-20s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-20s | %02d:%02d:%02d           | %02d:%02d:%02d\n", "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-20s | %02d:%02d:%02d           | %02d:%02d:%02d\n", "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-20s | %-20c | %-20c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-20s | Rs. %-16.2f | Rs. %-16.2f\n", "Price", a->price, b->price);
}

int main()
{
    struct PizzaOrder order1;
    struct PizzaOrder order2;
    int i;
    int cityResult;
    int valid1;
    int valid2;
    int sec1;
    int sec2;
    int addMins;

    printf("Enter Order 1 details:\n");
    printf("Order ID: ");
    scanf("%d", &order1.orderID);
    printf("Customer Name: ");
    scanf(" %[^\n]", order1.customerName);
    printf("Street: ");
    scanf(" %[^\n]", order1.address.street);
    printf("City: ");
    scanf(" %[^\n]", order1.address.city);
    printf("Postal Code: ");
    scanf(" %s", order1.address.postalCode);
    printf("Order Time (HH MM SS): ");
    scanf("%d %d %d", &order1.orderTime.hour, &order1.orderTime.minute, &order1.orderTime.second);
    printf("Pizza Size (S/M/L): ");
    scanf(" %c", &order1.pizzaSize);
    printf("Price: ");
    scanf("%f", &order1.price);

    printf("\nEnter Order 2 details:\n");
    printf("Order ID: ");
    scanf("%d", &order2.orderID);
    printf("Customer Name: ");
    scanf(" %[^\n]", order2.customerName);
    printf("Street: ");
    scanf(" %[^\n]", order2.address.street);
    printf("City: ");
    scanf(" %[^\n]", order2.address.city);
    printf("Postal Code: ");
    scanf(" %s", order2.address.postalCode);
    printf("Order Time (HH MM SS): ");
    scanf("%d %d %d", &order2.orderTime.hour, &order2.orderTime.minute, &order2.orderTime.second);
    printf("Pizza Size (S/M/L): ");
    scanf(" %c", &order2.pizzaSize);
    printf("Price: ");
    scanf("%f", &order2.price);

    cityResult = 0;
    for (i = 0; order1.address.city[i] != '\0' && order2.address.city[i] != '\0'; i++)
    {
        char c1 = tolower((unsigned char)order1.address.city[i]);
        char c2 = tolower((unsigned char)order2.address.city[i]);
        if (c1 != c2)
        {
            cityResult = c1 - c2;
            break;
        }
    }
    if (cityResult == 0)
    {
        cityResult = strlen(order1.address.city) - strlen(order2.address.city);
    }

    printf("\n");
    if (cityResult < 0)
    {
        printf("%s comes first alphabetically.\n", order1.address.city);
    }
    else if (cityResult > 0)
    {
        printf("%s comes first alphabetically.\n", order2.address.city);
    }
    else
    {
        printf("Both cities are the same.\n");
    }

    valid1 = 1;
    i = 0;
    while (order1.address.postalCode[i] != '\0')
    {
        if (!isdigit((unsigned char)order1.address.postalCode[i]))
        {
            valid1 = 0;
        }
        i++;
    }
    if (!valid1)
    {
        printf("Order 1 postal code: Invalid\n");
    }

    valid2 = 1;
    i = 0;
    while (order2.address.postalCode[i] != '\0')
    {
        if (!isdigit((unsigned char)order2.address.postalCode[i]))
        {
            valid2 = 0;
        }
        i++;
    }
    if (!valid2)
    {
        printf("Order 2 postal code: Invalid\n");
    }

    sec1 = order1.orderTime.hour * 3600 + order1.orderTime.minute * 60 + order1.orderTime.second;
    sec2 = order2.orderTime.hour * 3600 + order2.orderTime.minute * 60 + order2.orderTime.second;

    if (sec1 < sec2)
    {
        printf("Order 1 (%s) was placed earlier.\n", order1.customerName);
    }
    else if (sec2 < sec1)
    {
        printf("Order 2 (%s) was placed earlier.\n", order2.customerName);
    }
    else
    {
        printf("Both orders were placed at the exact same time.\n");
    }

    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", order1.customerName, order2.customerName);
    swapOrders(&order1, &order2);
    printf("After swap : Order 1 = %s, Order 2 = %s\n", order1.customerName, order2.customerName);

    do
    {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &addMins);
    } while (addMins < 1 || addMins > 120);

    order1.deliveryTime = order1.orderTime;
    order1.deliveryTime.minute += addMins;
    while (order1.deliveryTime.minute >= 60)
    {
        order1.deliveryTime.minute -= 60;
        order1.deliveryTime.hour += 1;
        if (order1.deliveryTime.hour >= 24)
        {
            order1.deliveryTime.hour = 0;
            printf("Next day delivery for Order 1\n");
        }
    }

    order2.deliveryTime = order2.orderTime;
    order2.deliveryTime.minute += addMins;
    while (order2.deliveryTime.minute >= 60)
    {
        order2.deliveryTime.minute -= 60;
        order2.deliveryTime.hour += 1;
        if (order2.deliveryTime.hour >= 24)
        {
            order2.deliveryTime.hour = 0;
            printf("Next day delivery for Order 2\n");
        }
    }

    printComparison(&order1, &order2);

    printf("\n");
    if (order1.price > order2.price)
    {
        printf("Order 1 has a higher price by Rs. %.2f\n", order1.price - order2.price);
    }
    else if (order2.price > order1.price)
    {
        printf("Order 2 has a higher price by Rs. %.2f\n", order2.price - order1.price);
    }
    else
    {
        printf("Both orders have the same price.\n");
    }

    return 0;
}