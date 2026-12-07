
#include <stdio.h>
#include "products.h"

int main(void)
{
    int choice;

    do
    {
        printf("\n========================================\n");
        printf("       INVENTORY MANAGEMENT SYSTEM     \n");
        printf("========================================\n");

        printf("\n1. Product Management\n");
        printf("2. Stock Management\n");
        printf("3. Sales Management\n");
        printf("4. Billing System\n");
        printf("5. Reports\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                product_menu();
                break;

            case 2:
                printf("\nStock Management is under development.\n");
                break;

            case 3:
                printf("\nSales Management is under development.\n");
                break;

            case 4:
                printf("\nBilling System is under development.\n");
                break;

            case 5:
                printf("\nReports are under development.\n");
                break;

            case 6:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
