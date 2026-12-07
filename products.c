
#include <stdio.h>
#include "structures.h"
#include "products.h"

#define MAX_PRODUCTS 100

struct product products[MAX_PRODUCTS];
int productCount = 0;

void addProduct(void)
{
    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nInventory is full!\n");
        return;
    }

    struct product p;

    printf("\nEnter Product ID: ");
    scanf("%d", &p.ID);

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.NAME);

    printf("Enter Product Price: ");
    scanf("%f", &p.PRICE);

    printf("Enter Quantity: ");
    scanf("%d", &p.QUANTITY);

    p.STOCK = p.QUANTITY;

    products[productCount] = p;
    productCount++;

    printf("\nProduct added successfully!\n");
}

void displayProducts(void)
{
    int i;

    if (productCount == 0)
    {
        printf("\nNo products available!\n");
        return;
    }

    printf("\nID\tNAME\t\tPRICE\tQUANTITY\n");

    for (i = 0; i < productCount; i++)
    {
        printf("%d\t%s\t\t%.2f\t%d\n",
               products[i].ID,
               products[i].NAME,
               products[i].PRICE,
               products[i].QUANTITY);
    }
}
void productDetails(void)
{
    int i, ID, found = 0;

    printf("\nEnter Product ID: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].ID == ID)
        {
            printf("\n========== PRODUCT DETAILS ==========\n");

            printf("Product ID: %d\n", products[i].ID);
            printf("Product Name: %s\n", products[i].NAME);
            printf("Product Price: %.2f\n", products[i].PRICE);
            printf("Original Quantity: %d\n", products[i].QUANTITY);
            printf("Current Stock: %d\n", products[i].STOCK);

            printf("=====================================\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct not found!\n");
    }
}
void searchProduct(void)
{
    int i, ID, found = 0;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].ID == ID)
        {
            printf("\nProduct Found!\n");

            printf("%d\t%s\t\t%.2f\t%d\n",
                   products[i].ID,
                   products[i].NAME,
                   products[i].PRICE,
                   products[i].QUANTITY);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct not found!\n");
    }
}
void updateProduct(void)
{
    int i, ID, found = 0;
    float newPrice;

    printf("\nEnter Product ID to update: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].ID == ID)
        {
            printf("\nProduct Found!\n");
            printf("Current Price: %.2f\n", products[i].PRICE);

            printf("Enter New Price: ");
            scanf("%f", &newPrice);

            products[i].PRICE = newPrice;

            printf("\nPrice updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct not found!\n");
    }
}
void deleteProduct(void)
{
    int i, j, ID, found = 0;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].ID == ID)
        {
            found = 1;

            for (j = i; j < productCount - 1; j++)
            {
                products[j] = products[j + 1];
            }

            productCount--;

            printf("\nProduct deleted successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct not found!\n");
    }
}

void product_menu(void)
{
    int choice;

    do
    {
        printf("\n========================================\n");
        printf("          PRODUCT MANAGEMENT            \n");
        printf("========================================\n");

        printf("\n1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Product Details\n");
        printf("4. Search Product\n");
        printf("5. Update Product\n");
        printf("6. Delete Product\n");
        printf("7. Return to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                productDetails();
                break;

            case 4:
                searchProduct();
                break;

            case 5:
                updateProduct();
                break;

            case 6:
                deleteProduct();
                break;

            case 7:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 7);
}
