#include <stdio.h>
#include "database.h"

// save the product stock//
void saveproduct(struct product p)
{

    FILE *fp;

    fp = fopen("products.txt", "a");

    if (fp == NULL)
    {
        printf("unable to open file");
        return;
    }

    fprintf(fp, "%d ", p.id);
    fprintf(fp, "%s ", p.name);
    fprintf(fp, "%f ", p.price);
    fprintf(fp, "%d\n", p.quantity);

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
        printf("unable to open file");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d ", &p.id, p.name, &p.price, &p.quantity) == 4)
    {

        printf("%d ", p.id);
        printf("%s ", p.name);
        printf("%f ", p.price);
        printf("%d\n", p.quantity);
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
        printf("unable to open file");
        return;
    }

    fprintf(fp, "%d ", s.id);
    fprintf(fp, "%s ", s.name);
    fprintf(fp, "%f ", s.amount);
    fprintf(fp, "%d\n", s.quantitysold);

    fclose(fp);
}

// read the sales
void readsales(void)
{

    struct sales s;
    FILE *fp;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        printf("unable to open file");
        return;
    }

    while (fscanf(fp, "%d %49s %f %d", &s.id, s.name, &s.amount, &s.quantitysold) == 4)
    {

        printf("%d ", s.id);
        printf("%s ", s.name);
        printf("%f ", s.amount);
        printf("%d\n", s.quantitysold);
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
        printf("unable to open file");
        return;
    }

    while (fscanf(fp, "%d %s %f %d", &s.id, s.name, &s.amount, &s.quantitysold) == 4)
    {

        total = total + (s.amount * s.quantitysold);
    }

    printf("total revenue is %.2f", total);
    fclose(fp);
}
