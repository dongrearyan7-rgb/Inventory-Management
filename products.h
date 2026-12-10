#ifndef PRODUCTS_H
#define PRODUCTS_H

#include "database.h"

#define MAX_PRODUCTS 500

/* Member 2: Product management */
int load_products(struct product products[], int max_count);
int save_products(const struct product products[], int count);
int find_product_index(const struct product products[], int count, int id);

struct product *findProductById(int id);
void displayAllProducts(void);
int updateProductStock(int id, int change);

void product_menu(void);

#endif
