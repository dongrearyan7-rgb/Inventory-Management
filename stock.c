#include <stdio.h>
#include "stock.h"
#include "database.h"

#define MAX_PRODUCTS 100

void stock_menu(void)
{
    struct product products[MAX_PRODUCTS];
    struct product p;

    int count, choice, id, qty, index, i;

    do
    {
        count = 0;

        FILE *fp = fopen("products.txt", "r");

        if (fp != NULL)
        {
            while (count < MAX_PRODUCTS &&
                   fscanf(fp, "%d %49s %f %d",
                          &p.id, p.name, &p.price, &p.quantity) == 4)
            {
                products[count] = p;
                count++;
            }

            fclose(fp);
        }

        printf("\n============= STOCK MANAGEMENT =============\n");
        printf("1. Add Stock\n");
        printf("2. Reduce Stock\n");
        printf("3. View Stock\n");
        printf("0. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2)
        {
            printf("Enter product ID: ");
            scanf("%d", &id);

            index = -1;

            for (i = 0; i < count; i++)
            {
                if (products[i].id == id)
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
            {
                printf("Product not found!\n");
                continue;
            }

            printf("Product: %s | Current stock: %d\n",
                   products[index].name,
                   products[index].quantity);

            printf("Enter quantity: ");
            scanf("%d", &qty);

            if (qty <= 0)
            {
                printf("Enter a positive quantity!\n");
                continue;
            }

            if (choice == 1)
            {
                products[index].quantity += qty;
            }
            else
            {
                if (qty > products[index].quantity)
                {
                    printf("Insufficient stock!\n");
                    continue;
                }

                products[index].quantity -= qty;
            }

            FILE *temp = fopen("temp.txt", "w");

            if (temp == NULL)
            {
                printf("Unable to update stock file!\n");
                continue;
            }

            for (i = 0; i < count; i++)
            {
                fprintf(temp, "%d %s %.2f %d\n",
                        products[i].id,
                        products[i].name,
                        products[i].price,
                        products[i].quantity);
            }

            fclose(temp);

            if (remove("products.txt") != 0)
            {
                printf("Unable to replace product file!\n");
                remove("temp.txt");
                continue;
            }

            if (rename("temp.txt", "products.txt") != 0)
            {
                printf("Unable to save updated stock!\n");
                continue;
            }

            printf("\nStock updated successfully!\n");
            printf("New stock: %d\n",
                   products[index].quantity);
        }
        else if (choice == 3)
        {
            printf("\n%-6s %-25s %10s\n",
                   "ID", "Product", "Quantity");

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
            printf("Invalid choice!\n");
        }

    } while (choice != 0);
}
