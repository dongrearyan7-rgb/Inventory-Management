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

    readsales();
}

void revenuereport(void)
{

    totalrevenue();
}

void stockreport(void)
{

    readproduct();
}

void lowstockreport(void)
{

    struct product p;
    FILE *fp;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("unable to open file");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d ", &p.id, p.name, &p.price, &p.quantity) == 4)
    {

        if (p.quantity < 5)
        {

            printf("%d ", p.id);
            printf("%s ", p.name);
            printf("%f ", p.price);
            printf("%d\n", p.quantity);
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
        printf("6. Exit\n");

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
            printf("EXIT REPORT MENU");
            break;

        default:
            printf("INVALID CHOICE");
        }

    } while (choice != 6);
}