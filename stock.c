#include <stdio.h>
#include "stock.h"
#include "products.h"

void stock_menu(void)
{
    struct product products[MAX_PRODUCTS];
    int count, choice, id, qty, index, i;

    do
    {
        count = load_products(products, MAX_PRODUCTS);

        printf("\n============= STOCK MANAGEMENT =============\n");
        printf("1. Add Stock\n");
        printf("2. Reduce Stock\n");
        printf("3. View Stock\n");
        printf("0. Back to Main Menu\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n' && !feof(stdin))
            {
            }
            choice = -1;
        }

        if (choice == 1 || choice == 2)
        {
            printf("Enter product ID: ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Invalid ID.\n");
                continue;
            }

            index = find_product_index(products, count, id);
            if (index == -1)
            {
                printf("Product not found.\n");
                continue;
            }

            printf("Product: %s | Current stock: %d\n",
                   products[index].name, products[index].quantity);

            printf("Enter quantity: ");
            if (scanf("%d", &qty) != 1 || qty <= 0)
            {
                while (getchar() != '\n' && !feof(stdin))
                {
                }
                printf("Enter a positive quantity.\n");
                continue;
            }

            if (choice == 1)
            {
                products[index].quantity += qty;
                printf("Stock added. New stock: %d\n",
                       products[index].quantity);
            }
            else
            {
                if (qty > products[index].quantity)
                {
                    printf("Insufficient stock.\n");
                    continue;
                }
                products[index].quantity -= qty;
                printf("Stock reduced. New stock: %d\n",
                       products[index].quantity);
            }

            save_products(products, count);
        }
        else if (choice == 3)
        {
            printf("\n%-6s %-25s %10s\n", "ID", "Product", "Quantity");
            for (i = 0; i < count; i++)
            {
                printf("%-6d %-25.25s %10d\n",
                       products[i].id,
                       products[i].name,
                       products[i].quantity);
            }
        }
        else if (choice != 0)
        {
            printf("Invalid choice.\n");
        }

    } while (choice != 0);
}
