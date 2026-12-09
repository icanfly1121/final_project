#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int id;
    int qty;            
    int cost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char id[16];        
    char name[32];      
    int price;          
    Batch *head;        
    Batch *tail;    
    struct Product *next;
} Product;

typedef struct CartItem {
    Product *product;  
    int qty;
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char id[16];
    CartItem *items;    
    struct Cart *next;
} Cart;

typedef struct Promo {
    int active;         
    char a[16];        
    int n;
    char b[16];
    int percent;
} Promo;

typedef struct Store {
    Product *products;  
    Cart *carts;       
    Promo promo;
    int revenue;
    int cogs;
    int gift_cost;
    int next_batch_id;
} Store;


void store_init(Store *store);

void store_free(Store *store);

Product *product_find(Store *store, char *pid);

Product *product_create(Store *store, char *pid, char *name);

void product_add_batch(Product *product, int batch_id, int qty, int unit_cost);

int product_stock(Product *product);

int product_stock_val(Product *product);

int product_take(Product *product, int qty);

Cart *cart_find(Store *store, char *cid);

void cart_create(Store *store, char *cid);

int cart_add_item(Cart *cart, Product *product, int qty);

int cart_qty_of(Cart *cart, char *pid);

void cart_close(Store *store, Cart *cart);

int store_import(Store *store, char *filename);

int store_save(Store *store, char *filename);

int store_load(Store *store, char *filename);
#endif
