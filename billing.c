#include <stdio.h>
#include "database.h"
#include "billing.h"

void billing_menu(void)
{
    int id, quantity;
    float total;
    struct product p;
    struct sales s;
    int found = 0;
    int available = 0;

    printf("\n--- BILLING SYSTEM ---\n");

    printf("Enter product ID: ");
    scanf("%d", &id);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0)
    {
        printf("Invalid quantity!\n");
        return;
    }

    FILE *fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open product file!\n");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d",
                  &p.id, p.name, &p.price, &p.quantity) == 4)
    {
        if (p.id == id)
        {
            found = 1;
            available = p.quantity;
            break;
        }
    }

    fclose(fp);

    if (found == 0)
    {
        printf("Product not found!\n");
        return;
    }

    if (quantity > available)
    {
        printf("Insufficient stock!\n");
        return;
    }

    total = p.price * quantity;

    printf("\n----- BILL -----\n");
    printf("Product: %s\n", p.name);
    printf("Price: %.2f\n", p.price);
    printf("Quantity: %d\n", quantity);
    printf("Total Amount: %.2f\n", total);
    printf("----------------\n");

    s.id = p.id;
    snprintf(s.name, sizeof(s.name), "%s", p.name);
    s.quantitysold = quantity;
    s.amount = p.price;

    savesales(s);

    updateproductstock(p.id, available - quantity);

    printf("\nSale saved successfully!\n");
    printf("Remaining stock: %d\n", available - quantity);
}
