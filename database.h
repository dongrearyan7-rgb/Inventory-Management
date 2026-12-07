#ifndef DATABASE_H
#define DATABASE_H

struct product{

int id;
char name[50];
float price;
int quantity;

};

void saveproduct(struct product p);

void readproduct(struct product p);

struct sales{

int id;
char name[10];
int quantitysold;
float amount;

};

void savesales(struct sales s);

void readsales(struct sales s);

void totalrevenue();

















#endif

