#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "database.h"
#include "products.h"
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

static void clear_input_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

static int read_int(const char *prompt)
{
    int value;
    printf("%s", prompt);
    while (scanf("%d", &value) != 1)
    {
        clear_input_line();
        printf("Invalid input. Enter a number: ");
    }
    return value;
}

static void read_customer(char customer[], int size, char phone[])
{
    int i, valid;

    printf("Customer name (one word): ");
    if (scanf("%49s", customer) != 1)
        strncpy(customer, "Customer", size);
    customer[size - 1] = '\0';

    do
    {
        printf("Customer phone (10 digits): ");
        if (scanf("%10s", phone) != 1)
            phone[0] = '\0';

        valid = (strlen(phone) == 10);
        for (i = 0; valid && i < 10; i++)
        {
            if (phone[i] < '0' || phone[i] > '9')
                valid = 0;
        }
        if (!valid)
            printf("Invalid phone number. Try again.\n");
    } while (!valid);
}

/* Save each sold product in Member 4's sales.txt format:
   id name unit_price quantity_sold */
static void save_bill_items(const struct bill_item items[], int item_count)
{
    int i;
    struct sales s;

    for (i = 0; i < item_count; i++)
    {
        s.id = items[i].id;
        strncpy(s.name, items[i].name, sizeof(s.name) - 1);
        s.name[sizeof(s.name) - 1] = '\0';
        s.amount = items[i].price; /* unit price */
        s.quantitysold = items[i].quantity;
        savesales(s);
    }
}

static void create_new_sale(void)
{
    struct bill_item items[MAX_BILL_ITEMS];
    struct product *p;
    int item_count = 0;
    int id, qty, i, existing_qty;
    int add_more;
    float subtotal = 0.0f, gst, grand_total;
    char customer[50], phone[11];
    time_t now;
    struct tm *today;

    read_customer(customer, sizeof(customer), phone);

    printf("\nAvailable products:\n");
    displayAllProducts();

    do
    {
        id = read_int("\nEnter product ID: ");
        p = findProductById(id);

        if (p == NULL)
        {
            printf("Product not found.\n");
            add_more = read_int("Try another product? (1=yes, 0=no): ");
            continue;
        }

        qty = read_int("Enter quantity: ");
        if (qty <= 0)
        {
            printf("Quantity must be positive.\n");
            add_more = read_int("Add another item? (1=yes, 0=no): ");
            continue;
        }

        existing_qty = 0;
        for (i = 0; i < item_count; i++)
        {
            if (items[i].id == p->id)
                existing_qty += items[i].quantity;
        }

        if (qty + existing_qty > p->quantity)
        {
            printf("Insufficient stock. Available: %d\n",
                   p->quantity - existing_qty);
            add_more = read_int("Try another item? (1=yes, 0=no): ");
            continue;
        }

        if (item_count >= MAX_BILL_ITEMS)
        {
            printf("Maximum bill item limit reached.\n");
            break;
        }

        items[item_count].id = p->id;
        strncpy(items[item_count].name, p->name,
                sizeof(items[item_count].name) - 1);
        items[item_count].name[sizeof(items[item_count].name) - 1] = '\0';
        items[item_count].price = p->price;
        items[item_count].quantity = qty;
        items[item_count].amount = p->price * qty;
        subtotal += items[item_count].amount;
        item_count++;

        printf("Added %s x %d\n", p->name, qty);
        add_more = read_int("Add another item? (1=yes, 0=no): ");

    } while (add_more == 1 && item_count < MAX_BILL_ITEMS);

    if (item_count == 0)
    {
        printf("No items added. Sale cancelled.\n");
        return;
    }

    gst = subtotal * GST_RATE / 100.0f;
    grand_total = subtotal + gst;

    printf("\n================ CUSTOMER BILL ================\n");
    now = time(NULL);
    today = localtime(&now);
    printf("Customer: %s\n", customer);
    printf("Phone: %s\n", phone);
    if (today != NULL)
        printf("Date: %02d-%02d-%04d\n",
               today->tm_mday, today->tm_mon + 1, today->tm_year + 1900);
    printf("-----------------------------------------------\n");
    printf("%-20s %8s %5s %10s\n", "Product", "Price", "Qty", "Amount");
    for (i = 0; i < item_count; i++)
    {
        printf("%-20.20s %8.2f %5d %10.2f\n",
               items[i].name, items[i].price,
               items[i].quantity, items[i].amount);
    }
    printf("-----------------------------------------------\n");
    printf("Subtotal: %.2f\n", subtotal);
    printf("GST (18%%): %.2f\n", gst);
    printf("Grand Total: %.2f\n", grand_total);

    if (read_int("Confirm sale? (1=yes, 0=no): ") != 1)
    {
        printf("Sale cancelled. Stock not changed.\n");
        return;
    }

    /* Reduce stock and persist it through Member 2's product file code. */
    for (i = 0; i < item_count; i++)
    {
        if (!updateProductStock(items[i].id, -items[i].quantity))
        {
            printf("Could not update stock for product ID %d.\n",
                   items[i].id);
            printf("Please check product stock before retrying.\n");
            return;
        }
    }

    /* Persist sold item rows using Member 4's existing database function. */
    save_bill_items(items, item_count);

    printf("Sale saved successfully.\n");
}

static void view_sales_history(void)
{
    /* Member 4's function reads the same sales.txt file. */
    readsales();
}

void salesMenu(void)
{
    int choice;

    do
    {
        printf("\n===== SALES & BILLING MENU =====\n");
        printf("1. New Sale / Generate Bill\n");
        printf("2. View Sales History\n");
        printf("0. Back to Main Menu\n");
        choice = read_int("Enter your choice: ");

        switch (choice)
        {
        case 1:
            create_new_sale();
            break;
        case 2:
            view_sales_history();
            break;
        case 0:
            printf("Returning to main menu...\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
}

/* Compatibility wrapper if Member 1 keeps a separate Billing menu option. */
void billing_menu(void)
{
    salesMenu();
}
