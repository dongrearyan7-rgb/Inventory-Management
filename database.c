
#include <stdio.h>
#include "database.h"

// save the product stock//
void saveproduct(struct product p)
{
    FILE *fp;

    fp = fopen("products.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    fprintf(fp, "%d %s %.2f %d\n",
            p.id, p.name, p.price, p.quantity);

    fclose(fp);
}

// display the product stock//
void readproduct(void)
{
    struct product p;
    FILE *fp;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d",
                  &p.id, p.name, &p.price, &p.quantity) == 4)
    {
        printf("%d %s %.2f %d\n",
               p.id, p.name, p.price, p.quantity);
    }

    fclose(fp);
}

// save the sales//
void savesales(struct sales s)
{
    FILE *fp;

    fp = fopen("sales.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    fprintf(fp, "%d %s %.2f %d\n",
            s.id, s.name, s.amount, s.quantitysold);

    fclose(fp);
}

// read the sales//
void readsales(void)
{
    struct sales s;
    FILE *fp;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d",
                  &s.id, s.name, &s.amount, &s.quantitysold) == 4)
    {
        printf("%d %s %.2f %d\n",
               s.id, s.name, s.amount, s.quantitysold);
    }

    fclose(fp);
}

// find total revenue//
void totalrevenue(void)
{
    struct sales s;
    float total = 0;

    FILE *fp;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d",
                  &s.id, s.name, &s.amount, &s.quantitysold) == 4)
    {
        total = total + (s.amount * s.quantitysold);
    }

    printf("Total revenue is %.2f\n", total);

    fclose(fp);
}

// update product stock//
void updateproductstock(int id, int newquantity)
{
    struct product p;
    FILE *fp;
    FILE *temp;
    int found = 0;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open product file!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %f %d",
                  &p.id, p.name, &p.price, &p.quantity) == 4)
    {
        if (p.id == id)
        {
            p.quantity = newquantity;
            found = 1;
        }

        fprintf(temp, "%d %s %.2f %d\n",
                p.id, p.name, p.price, p.quantity);
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("Product not found!\n");
        remove("temp.txt");
        return;
    }

    if (remove("products.txt") != 0)
    {
        printf("Unable to replace product file!\n");
        remove("temp.txt");
        return;
    }

    if (rename("temp.txt", "products.txt") != 0)
    {
        printf("Unable to rename temporary file!\n");
        return;
    }

    printf("Product stock updated successfully!\n");
}
