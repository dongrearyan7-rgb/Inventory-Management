#include <stdio.h>
#include "structures.h"
#include "products.h"
#include "database.h"

#define MAX_PRODUCTS 100

struct product products[MAX_PRODUCTS];
int productCount = 0;

// Load products from file
void loadProducts(void)
{
    FILE *fp;

    productCount = 0;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
        return;

    while (productCount < MAX_PRODUCTS &&
           fscanf(fp, "%d %49s %f %d",
                  &products[productCount].id,
                  products[productCount].name,
                  &products[productCount].price,
                  &products[productCount].quantity) == 4)
    {
        productCount++;
    }

    fclose(fp);
}

// Save all products to file
void saveAllProducts(void)
{
    int i;
    FILE *fp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save products!\n");
        return;
    }

    for (i = 0; i < productCount; i++)
    {
        fprintf(fp, "%d %s %.2f %d\n",
                products[i].id,
                products[i].name,
                products[i].price,
                products[i].quantity);
    }

    fclose(fp);

    remove("products.txt");
    rename("temp.txt", "products.txt");
}

// Add product
void addProduct(void)
{
    int i;
    struct product p;

    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nInventory is full!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == p.id)
        {
            printf("\nProduct ID already exists!\n");
            return;
        }
    }

    printf("Enter Product Name: ");
    scanf("%49s", p.name);

    printf("Enter Product Price: ");
    scanf("%f", &p.price);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    saveproduct(p);

    products[productCount] = p;
    productCount++;

    printf("\nProduct added successfully!\n");
}

// Display products
void displayProducts(void)
{
    printf("\n--- PRODUCT LIST ---\n");
    readproduct();
}

// Product details
void productDetails(void)
{
    int i, ID, found = 0;

    printf("\nEnter Product ID: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == ID)
        {
            printf("\n========== PRODUCT DETAILS ==========\n");
            printf("Product ID: %d\n", products[i].id);
            printf("Product Name: %s\n", products[i].name);
            printf("Product Price: %.2f\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            printf("=====================================\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nProduct not found!\n");
}

// Search product
void searchProduct(void)
{
    int i, ID, found = 0;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == ID)
        {
            printf("\nProduct Found!\n");
            printf("%d\t%s\t%.2f\t%d\n",
                   products[i].id,
                   products[i].name,
                   products[i].price,
                   products[i].quantity);

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nProduct not found!\n");
}

// Update product price
void updateProduct(void)
{
    int i, ID, found = 0;
    float newPrice;

    printf("\nEnter Product ID to update: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == ID)
        {
            printf("Current Price: %.2f\n", products[i].price);
            printf("Enter New Price: ");
            scanf("%f", &newPrice);

            products[i].price = newPrice;

            saveAllProducts();

            printf("\nProduct price updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nProduct not found!\n");
}

// Delete product
void deleteProduct(void)
{
    int i, j, ID, found = 0;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &ID);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == ID)
        {
            for (j = i; j < productCount - 1; j++)
            {
                products[j] = products[j + 1];
            }

            productCount--;

            saveAllProducts();

            printf("\nProduct deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nProduct not found!\n");
}

// Product menu
void product_menu(void)
{
    int choice;

    do
    {
        loadProducts();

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
            printf("\nInvalid choice!\n");
        }

    } while (choice != 7);
}
