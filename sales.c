#include <stdio.h>
#include <string.h>
#include <time.h>
#include "database.h"
#include "sales.h"

#define MAX_BILL_ITEMS 50
#define GST_RATE 18.0f

struct bill_item
{
    int id;
    char name[50];
    float price;
    int quantity;
    float amount;
};

// Create new sale and generate bill
static void create_new_sale(void)
{
    struct bill_item items[MAX_BILL_ITEMS];
    struct product p;
    struct sales s;

    int count = 0;
    int id, qty, i, choice;
    int found, existing_qty;
    int currentQuantity;

    float subtotal = 0;
    float gst, grand_total;

    char customer[50];
    char phone_number[11];

    time_t now;
    struct tm *today;

    printf("\nEnter Customer Name: ");
    scanf("%49s", customer);

    printf("Enter Customer Phone: ");
    scanf("%10s", phone_number);

    printf("\n========== AVAILABLE PRODUCTS ==========\n");
    readproduct();

    do
    {
        if (count >= MAX_BILL_ITEMS)
        {
            printf("Maximum bill items reached!\n");
            break;
        }

        printf("\nEnter Product ID: ");
        scanf("%d", &id);

        FILE *fp = fopen("products.txt", "r");

        if (fp == NULL)
        {
            printf("Unable to open product file!\n");
            return;
        }

        found = 0;

        while (fscanf(fp, "%d %49s %f %d",
                      &p.id, p.name, &p.price, &p.quantity) == 4)
        {
            if (p.id == id)
            {
                found = 1;
                break;
            }
        }

        fclose(fp);

        if (found == 0)
        {
            printf("Product not found!\n");

            printf("Add another item? (1 = Yes, 0 = No): ");
            scanf("%d", &choice);

            continue;
        }

        printf("Product: %s\n", p.name);
        printf("Price: %.2f\n", p.price);
        printf("Available Stock: %d\n", p.quantity);

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        if (qty <= 0)
        {
            printf("Invalid quantity!\n");
            choice = 0;
            continue;
        }

        existing_qty = 0;

        for (i = 0; i < count; i++)
        {
            if (items[i].id == id)
            {
                existing_qty += items[i].quantity;
            }
        }

        if (qty + existing_qty > p.quantity)
        {
            printf("Insufficient stock!\n");
            printf("Available quantity for this bill: %d\n",
                   p.quantity - existing_qty);

            printf("Add another item? (1 = Yes, 0 = No): ");
            scanf("%d", &choice);

            continue;
        }

        items[count].id = p.id;
        strcpy(items[count].name, p.name);
        items[count].price = p.price;
        items[count].quantity = qty;
        items[count].amount = p.price * qty;

        subtotal += items[count].amount;

        count++;

        printf("\nProduct added to bill!\n");

        printf("Add another item? (1 = Yes, 0 = No): ");
        scanf("%d", &choice);

    } while (choice == 1);

    if (count == 0)
    {
        printf("\nNo products added to bill!\n");
        return;
    }

    // Calculate GST and total
    gst = subtotal * GST_RATE / 100;
    grand_total = subtotal + gst;

    // Get current date
    now = time(NULL);
    today = localtime(&now);

    // Display bill
    printf("\n========================================\n");
    printf("              CUSTOMER BILL             \n");
    printf("========================================\n");

    printf("Customer Name: %s\n", customer);
    printf("Phone Number: %d\n", phone_number);
    if (today != NULL)
    {
        printf("Date: %02d-%02d-%04d\n",
               today->tm_mday,
               today->tm_mon + 1,
               today->tm_year + 1900);
    }

    printf("----------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("\nProduct: %s\n", items[i].name);
        printf("Price: %.2f\n", items[i].price);
        printf("Quantity: %d\n", items[i].quantity);
        printf("Amount: %.2f\n", items[i].amount);
    }

    printf("----------------------------------------\n");
    printf("Subtotal: %.2f\n", subtotal);
    printf("GST (18%%): %.2f\n", gst);
    printf("Grand Total: %.2f\n", grand_total);

    printf("========================================\n");

    printf("\nConfirm Sale? (1 = Yes, 0 = No): ");
    scanf("%d", &choice);

    if (choice != 1)
    {
        printf("\nSale Cancelled!\n");
        return;
    }

    // Update stock after closing the product file
    for (i = 0; i < count; i++)
    {
        FILE *fp = fopen("products.txt", "r");

        if (fp == NULL)
        {
            printf("Unable to open product file!\n");
            return;
        }

        found = 0;
        currentQuantity = 0;

        while (fscanf(fp, "%d %49s %f %d",
                      &p.id, p.name, &p.price, &p.quantity) == 4)
        {
            if (p.id == items[i].id)
            {
                found = 1;
                currentQuantity = p.quantity;
                break;
            }
        }

        fclose(fp);

        if (found == 1)
        {
            updateproductstock(p.id,
                               currentQuantity - items[i].quantity);
        }
    }

    // Save sales records
    for (i = 0; i < count; i++)
    {
        s.id = items[i].id;

        strcpy(s.name, items[i].name);

        s.quantitysold = items[i].quantity;

        // Store unit price for revenue calculation
        s.amount = items[i].price;

        savesales(s);
    }

    printf("\nSale saved successfully!\n");
}

// View sales history
static void view_sales_history(void)
{
    printf("\n========== SALES HISTORY ==========\n");

    readsales();
}

// Sales menu
void salesMenu(void)
{
    int choice;

    do
    {
        printf("\n========================================\n");
        printf("              SALES MANAGEMENT           \n");
        printf("========================================\n");

        printf("\n1. New Sale / Generate Bill\n");
        printf("2. View Sales History\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            create_new_sale();
            break;

        case 2:
            view_sales_history();
            break;

        case 0:
            printf("\nReturning to Main Menu...\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 0);
}


