#ifndef DATABASE_H
#define DATABASE_H

#include "structures.h"

void saveproduct(struct product p);
void readproduct(void);

struct sales
{
    int id;
    char name[50];
    int quantitysold;
    float amount;
};

void savesales(struct sales s);
void readsales(void);
void totalrevenue(void);

void updateproductstock(int id, int newquantity);

#endif
