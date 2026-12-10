
#include <stdio.h>
#include "database.h"
#include "billing.h"

void billing_menu(void)
{
    int id, quantity;
    float total;
    struct product p;

    printf("\n--- BILLING SYSTEM ---\n");

    printf("Enter product ID: ");
    scanf("%d", &id);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    FILE *fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open product file!\n");
        return;
    }

    int found = 0;

    while (fscanf(fp, "%d %49s %f %d",
                  &p.id, p.name, &p.price, &p.quantity) == 4)
    {
        if (p.id == id)
        {
            found = 1;

            if (quantity <= 0 || quantity > p.quantity)
            {
                printf("Invalid quantity or insufficient stock!\n");
            }
            else
            {
                total = p.price * quantity;

                printf("\n----- BILL -----\n");
                printf("Product: %s\n", p.name);
                printf("Price: %.2f\n", p.price);
                printf("Quantity: %d\n", quantity);
                printf("Total Amount: %.2f\n", total);
                printf("----------------\n");
            }

            break;
        }
    }

    if (found == 0)
    {
        printf("Product not found!\n");
    }

    fclose(fp);
}
