#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"

void store_init(Store* store){
    store->products = NULL;
    store->carts = NULL;
    store->promo.active = 0;
    store->revenue = 0;
    store->cogs = 0;
    store->gift_cost = 0;
    store->next_batch_id = 1;
}

static void free_product(Product* head){
    while(head){
        Batch* temp = head->head;
        while(temp){
            Batch* next = temp->next;
            free(temp);
            temp = next;
        }
        Product* next = head->next;
        free(head);
        head = next;
    }
}

void store_free(Store* store){
    free_product(store->products);
    Cart* temp = store->carts;
    while(temp){
        Cart* next = temp->next;
        cart_close(store,temp);
        temp = next;
    }
    store_init(store);
}

int store_import(Store* store, char* filename){
    FILE* fp = fopen(filename, "r");
    if(!fp) return -1;

    char line[140];
    int count = 0;
    while(fgets(line, sizeof(line), fp) != NULL){
        int len = strlen(line);
        for(int i = 0; i < len; i++){
            if(line[i] == '\n' || line[i] == '\r') line[i] = '\0';
        }
        
        char* s1 = strstr(line, "###");
        char* s2 = strstr(s1 + 3, "@@@");
        char* s3 = strstr(s2 + 3, "&&&");
        *s1 = '\0';
        *s2 = '\0';

        char* id = line;
        char* name = s1 + 3;
        int qty = atoi(s2 + 3);
        int cost = atoi(s3 + 3);

        Product* product = product_find(store, id);
        if(!product) product = product_create(store, id, name);
        product_add_batch(product, store->next_batch_id, qty, cost);
        store->next_batch_id++;
        count++;
    }
    fclose(fp);
    return count;
}

Product *product_find(Store* store, char* pid){
    Product* temp = store->products;
    while(temp){
        if(strcmp(temp->id, pid) == 0){
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

Product* product_create(Store* store,  char* pid, char* name){
    Product* new = malloc(sizeof(Product));
    new->price = -1;
    strcpy(new->id, pid);
    strcpy(new->name, name);
    new->head = NULL;
    new->tail = NULL;
    new->next = NULL;
    Product* temp = store->products;
    if(!temp){
        store->products = new;
        return new;
    }
    if(strcmp(new->id, temp->id) < 0){
        new->next = store->products;
        store->products = new;
        return new;
    }
    while(temp->next && strcmp(new->id, temp->next->id) > 0){
        temp = temp->next;
    }
    new->next = temp->next;
    temp->next = new;
    return new;
}


void product_add_batch(Product* product, int batch_id, int qty, int cost){
    Batch* new = malloc(sizeof(Batch));
    new->cost = cost;
    new->id = batch_id;
    new->qty = qty;
    new->next = NULL;
    if(!product->tail){
        product->head = new;
        product->tail = new;
    }
    else{
        product->tail->next = new;
        product->tail = new;
    }
    return;
}

int product_stock(Product* product){
    Batch* temp = product->head;
    if(!temp) return 0;
    int total = 0;
    while(temp){
        total += temp->qty;
        temp = temp->next;
    }
    return total;
}

int product_stock_val(Product* product){
    Batch* temp = product->head;
    if(!temp) return 0;
    int total = 0;
    while(temp){
        total += temp->qty * temp->cost;
        temp = temp->next;
    }
    return total;
}

int product_take(Product* product, int qty){
    int total = 0;
    while(qty != 0){
        Batch *temp = product->head;
        int rest = temp->qty;
        if(qty >= rest){
            total += rest * temp->cost;
            product->head = temp->next;
            free(temp);
            qty -= rest;
        }
        else{
            total += qty * temp->cost;
            temp->qty -= qty;
            qty = 0;
        }
    }

    if(!product->head) product->tail = NULL;
    return total;
}


Cart* cart_find(Store* store, char* cid){
    Cart* temp = store->carts;
    if(!temp) return NULL;
    while(temp){
        if(strcmp(cid, temp->id) == 0) return temp;
        temp = temp->next;
    }
    return NULL;
}

void cart_create(Store* store, char* cid){
    Cart* head = store->carts;
    Cart* new = malloc(sizeof(Cart));
    strcpy(new->id, cid);
    new->items = NULL;
    new->next = NULL;
    if(!head) store->carts = new;
    else{
        new->next = store->carts;
        store->carts = new;
    }
    return;
}

int cart_add_item(Cart* cart, Product* product, int qty){
    CartItem* temp = cart->items;
    if(!temp){
        temp = malloc(sizeof(CartItem));
        temp->product = product;
        temp->qty = qty;
        temp->next = NULL;
        cart->items = temp;
        return qty;
    }
    if(strcmp(product->id, temp->product->id) < 0){
        CartItem* new = malloc(sizeof(CartItem));
        new->next = temp;
        new->product = product;
        new->qty = qty;
        cart->items = new;
        return qty;
    }
    while(temp){
        if(temp->product == product){
            temp->qty += qty;
            return temp->qty;
        }
        temp = temp->next;
    }
    temp = malloc(sizeof(CartItem));
    temp->product =  product;
    temp->qty = qty;
    CartItem* cur = cart->items;
    while(cur->next && strcmp(temp->product->id, cur->next->product->id) > 0){
        cur = cur->next;
    }
    temp->next = cur->next;
    cur->next = temp;
    return qty;
}

int cart_qty_of(Cart* cart, char* cid){
    CartItem* temp = cart->items;
    while(temp){
        if(strcmp(temp->product->id, cid) == 0){
            return temp->qty;
        }
        temp = temp->next;
    }

    return 0;
}

static void free_cart_items(CartItem* head){
    while(head){
        CartItem* temp = head->next;
        free(head);
        head = temp;
    }
}


void cart_close(Store* store, Cart* cart){
    if(cart == store->carts){
        store->carts = cart->next;
        free_cart_items(cart->items);
        free(cart);
        return;
    }

    Cart* temp = store->carts;
    while(temp){
        if(temp->next == cart){
            temp->next = cart->next;
            free_cart_items(cart->items);
            free(cart);
            return;
        }
        temp = temp->next;
    }
}


int store_save(Store* store, char* filename){
    FILE* fp = fopen(filename, "w");
    if(!fp) return 0;
    fprintf(fp, "NEXT_BATCH %d\n", store->next_batch_id);
    int ct = 0;
    int bt = 0;
    Product* temp = store->products;
    while(temp){
        ct++;
        Batch* b = temp->head;
        while(b){
            bt++;
            b = b->next;
        }
        temp = temp->next;
    }
    
    fprintf(fp, "PRODUCTS %d\n", ct);
    temp = store->products;
    for(int i  = 0; i < ct; i++){
        fprintf(fp, "%s %d\n", temp->id, temp->price);
        fprintf(fp, "%s\n", temp->name);
        temp = temp->next;
    }
    fprintf(fp, "PROMO %d\n", store->promo.active);
    if(store->promo.active){
        fprintf(fp, "%s %d %s %d\n", store->promo.a, store->promo.n, store->promo.b, store->promo.percent);
    }
    fprintf(fp, "TOTALS %d %d %d\n", store->revenue, store->cogs, store->gift_cost);
    fprintf(fp, "BATCHES %d\n", bt);
    temp = store->products;
    while(temp){
        Batch* b = temp->head;
        while(b){
            fprintf(fp, "%s %d %d %d\n", temp->id, b->id, b->qty, b->cost);
            b = b->next;
        }
        temp = temp->next;
    }
    fclose(fp);
    return 1;
}


int store_load(Store* store, char* filename){
    FILE* fp = fopen(filename, "r");
    if(!fp) return 0;

    Store new_store;
    store_init(&new_store);
    char line[140];

    fgets(line, sizeof(line), fp);
    sscanf(line, "NEXT_BATCH %d", &new_store.next_batch_id);

    int count = 0;
    fgets(line, sizeof(line), fp);
    sscanf(line, "PRODUCTS %d", &count);
    for(int i = 0; i < count; i++){
        char id[16];
        int price;
        fgets(line, sizeof(line), fp);
        sscanf(line, "%s %d", id, &price);
        fgets(line, sizeof(line), fp);
        int len = strlen(line);
        for(int j = 0; j < len; j++){
            if(line[j] == '\n' || line[j] == '\r'){
                line[j] = '\0';
            }
        }
        
        Product* product = product_create(&new_store, id, line);
        product->price = price;
    }

    fgets(line, sizeof(line), fp);
    sscanf(line, "PROMO %d", &new_store.promo.active);
    if(new_store.promo.active){
        fgets(line, sizeof(line), fp);
        sscanf(line, "%s %d %s %d", new_store.promo.a, &new_store.promo.n, new_store.promo.b, &new_store.promo.percent);
    }

    fgets(line, sizeof(line), fp);
    sscanf(line, "TOTALS %d %d %d", &new_store.revenue, &new_store.cogs, &new_store.gift_cost);

    int bcount = 0;
    fgets(line, sizeof(line), fp);
    sscanf(line, "BATCHES %d", &bcount);
    for(int i = 0; i < bcount; i++){
        char pid[16];
        int bid, qty, cost;
        fgets(line, sizeof(line), fp);
        sscanf(line, "%s %d %d %d", pid, &bid, &qty, &cost);
        Product* product = product_find(&new_store, pid);
        if(product) product_add_batch(product, bid, qty, cost);
    }

    fclose(fp);
    store_free(store);
    *store = new_store;
    return 1;
}

