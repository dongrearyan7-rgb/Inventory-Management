#ifndef DATABASE_H
#define DATABASE_H

struct product{

int id;
char name[50];
float price;
int quantity;

};

void saveproduct(struct product p);

void readproduct(void);

struct sales{

int id;
char name[10];
int quantitysold;
float amount;

};

void savesales(struct sales s);

void readsales(void);

void totalrevenue();


#endif

