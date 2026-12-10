#include <stdio.h>
#include <string.h>
#include "products.h"

/* Read products.txt using Member 4's exact text-file format:
   id name price quantity */
int load_products(struct product products[], int max_count)
{
    FILE *fp = fopen("products.txt", "r");
    int count = 0;

    if (fp == NULL)
        return 0;

    while (count < max_count &&
           fscanf(fp, "%d %49s %f %d",
                  &products[count].id,
                  products[count].name,
                  &products[count].price,
                  &products[count].quantity) == 4)
    {
        count++;
    }

    fclose(fp);
    return count;
}

/* Rewrite the same products.txt file in Member 4's format. */
int save_products(const struct product products[], int count)
{
    FILE *fp = fopen("products.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("Unable to open products.txt for saving.\n");
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d %s %.2f %d\n",
                products[i].id,
                products[i].name,
                products[i].price,
                products[i].quantity);
    }

    fclose(fp);
    return 1;
}

int find_product_index(const struct product products[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (products[i].id == id)
            return i;
    }
    return -1;
}

/* Static cache lets Member 3 find a product using the same product data. */
struct product *findProductById(int id)
{
    static struct product products[MAX_PRODUCTS];
    int count = load_products(products, MAX_PRODUCTS);
    int index = find_product_index(products, count, id);

    if (index == -1)
        return NULL;

    return &products[index];
}

void displayAllProducts(void)
{
    struct product products[MAX_PRODUCTS];
    int count = load_products(products, MAX_PRODUCTS);
    int i;

    if (count == 0)
    {
        printf("\nNo products found.\n");
        return;
    }

    printf("\n%-6s %-20s %12s %10s\n",
           "ID", "Name", "Price", "Quantity");
    printf("------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-6d %-20.20s %12.2f %10d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity);
    }
}

/* change can be positive (add stock) or negative (reduce stock). */
int updateProductStock(int id, int change)
{
    struct product products[MAX_PRODUCTS];
    int count = load_products(products, MAX_PRODUCTS);
    int index = find_product_index(products, count, id);

    if (index == -1)
        return 0;

    if (products[index].quantity + change < 0)
        return 0;

    products[index].quantity += change;
    return save_products(products, count);
}

void product_menu(void)
{
    struct product products[MAX_PRODUCTS], p;
    int count, choice, id, index, i;

    do
    {
        count = load_products(products, MAX_PRODUCTS);

        printf("\n========== PRODUCT MANAGEMENT ==========\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("0. Back to Main Menu\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n' && !feof(stdin))
            {
            }
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            if (count >= MAX_PRODUCTS)
            {
                printf("Product storage is full.\n");
                break;
            }

            printf("Enter product ID: ");
            if (scanf("%d", &p.id) != 1)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid ID.\n");
                break;
            }

            if (find_product_index(products, count, p.id) != -1)
            {
                printf("This ID already exists.\n");
                break;
            }

            printf("Enter product name (one word): ");
            if (scanf("%49s", p.name) != 1)
                break;

            printf("Enter price: ");
            if (scanf("%f", &p.price) != 1 || p.price < 0)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid price.\n");
                break;
            }

            printf("Enter opening quantity: ");
            if (scanf("%d", &p.quantity) != 1 || p.quantity < 0)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid quantity.\n");
                break;
            }

            products[count++] = p;
            if (save_products(products, count))
                printf("Product added successfully.\n");
            break;

        case 2:
            displayAllProducts();
            break;

        case 3:
            printf("Enter product ID to search: ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid ID.\n");
                break;
            }

            index = find_product_index(products, count, id);
            if (index == -1)
                printf("Product not found.\n");
            else
                printf("ID: %d | Name: %s | Price: %.2f | Quantity: %d\n",
                       products[index].id, products[index].name,
                       products[index].price, products[index].quantity);
            break;

        case 4:
            printf("Enter product ID to update: ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid ID.\n");
                break;
            }

            index = find_product_index(products, count, id);
            if (index == -1)
            {
                printf("Product not found.\n");
                break;
            }

            printf("New name (one word): ");
            if (scanf("%49s", products[index].name) != 1)
                break;

            printf("New price: ");
            if (scanf("%f", &products[index].price) != 1 ||
                products[index].price < 0)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid price; update cancelled.\n");
                break;
            }

            if (save_products(products, count))
                printf("Product updated successfully.\n");
            break;

        case 5:
            printf("Enter product ID to delete: ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid ID.\n");
                break;
            }

            index = find_product_index(products, count, id);
            if (index == -1)
            {
                printf("Product not found.\n");
                break;
            }

            for (i = index; i < count - 1; i++)
                products[i] = products[i + 1];

            count--;
            if (save_products(products, count))
                printf("Product deleted successfully.\n");
            break;

        case 0:
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}
