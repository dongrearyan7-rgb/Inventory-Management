#include <stdio.h>
#include "database.h"
#include "reports.h"

void productreport(void)
{
    printf("\n===== PRODUCT REPORT =====\n");
    readproduct();
}

void salesreport(void)
{
    printf("\n===== SALES REPORT =====\n");
    readsales();
}

void revenuereport(void)
{
    printf("\n===== REVENUE REPORT =====\n");
    totalrevenue();
    printf("\n");
}

void stockreport(void)
{
    printf("\n===== STOCK REPORT =====\n");
    readproduct();
}

void lowstockreport(void)
{
    struct product p;
    FILE *fp;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    printf("\n===== LOW STOCK PRODUCTS =====\n");

    while (fscanf(fp, "%d %49s %f %d",
                  &p.id, p.name, &p.price, &p.quantity) == 4)
    {
        if (p.quantity < 5)
        {
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Price: %.2f\n", p.price);
            printf("Quantity: %d\n", p.quantity);
            printf("-------------------------\n");
        }
    }

    fclose(fp);
}

void report_menu(void)
{
    int choice;

    do
    {
        printf("\n========== REPORT MENU ==========\n");
        printf("1. Product Report\n");
        printf("2. Sales Report\n");
        printf("3. Revenue Report\n");
        printf("4. Stock Report\n");
        printf("5. Low Stock Report\n");
        printf("6. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            productreport();
            break;

        case 2:
            salesreport();
            break;

        case 3:
            revenuereport();
            break;

        case 4:
            stockreport();
            break;

        case 5:
            lowstockreport();
            break;

        case 6:
            printf("Returning to main menu...\n");
            break;

        default:
            printf("Invalid choice!\n");
            break;
        }

    } while (choice != 6);
}
