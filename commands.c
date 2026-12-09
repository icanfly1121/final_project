#include <stdio.h>
#include "commands.h"
#include<string.h>

void cmd_import(Store* store, char* filename){
    int res = store_import(store, filename);
    if(res == -1){
        printf("ERR FILE_OPEN\n");
    }
    else{
        printf("OK IMPORT %d\n", res);
    }
}

void cmd_price(Store* store, char* pid, int price){
    Product* temp = product_find(store, pid);
    if(!temp){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    temp->price = price;
    printf("OK PRICE %s %d\n", pid, price);
}

void cmd_query(Store* store, char* pid){
    Product* temp = product_find(store, pid);
    if(!temp){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    if(temp->price != -1) printf("QUERY %s %s price=%d stock=%d\n", pid, temp->name, temp->price, product_stock(temp));
    else printf("QUERY %s %s price=none stock=%d\n", pid, temp->name, product_stock(temp));
    Batch* batch = temp->head;
    while(batch){
        printf("  #%d qty=%d cost=%d\n", batch->id, batch->qty, batch->cost);
        batch = batch->next;
    }
}

void cmd_report(Store* store){
    printf("REPORT\n");
    Product* cur = store->products;
    while(cur){
        int sto = product_stock(cur);
        if(sto > 0)printf("  %s stock=%d value=%d\n", cur->id, sto, product_stock_val(cur));
        cur = cur->next;
    }
    printf("REVENUE %d\n", store->revenue);
    printf("COGS %d\n", store->cogs);
    printf("GIFTCOST %d\n", store->gift_cost);
    printf("PROFIT %d\n", store->revenue - store->cogs - store->gift_cost);
}

void cmd_cart(Store* store, char* cid){
    cart_create(store, cid);
    printf("OK CART %s\n", cid);
}

void cmd_add(Store* store, char* cid, char* pid, int qty){
    Cart* cart = cart_find(store, cid);
    Product* pro = product_find(store, pid);
    if(!cart){
        printf("ERR NO_CART\n");
        return;
    }
    if(!pro){
        printf("ERR NO_PRODUCT\n");;
        return;
    }

    int res = cart_add_item(cart, pro, qty);
    printf("OK ADD %s %s %d\n", cid, pid, res);
}

void cmd_promo(Store* store, char* a, int n, char*b, int percent){
    strcpy(store->promo.a, a);
    strcpy(store->promo.b, b);
    store->promo.n = n;
    store->promo.percent = percent;
    store->promo.active = 1;
    printf("OK PROMO\n");
}

void cmd_save(Store* store, char* filename){
    if(store_save(store, filename)){
        printf("OK SAVE\n");
        return;
    }
    printf("ERR FILE_OPEN\n");
}

void cmd_load(Store* store, char* filename){
    if(store_load(store, filename)) printf("OK LOAD\n");
    else printf("ERR FILE_OPEN\n");
}

void cmd_checkout(Store* store, char* cid){
    Cart* cart = cart_find(store, cid);
    if(!cart){
        printf("ERR NO_CART\n");
        return ;
    }
    CartItem* item = cart->items;
    while(item){
        if(item->product->price == -1){
            printf("ERR NO_PRICE\n");
            cart_close(store,cart);
            return ;
        }
        if(product_stock(item->product) < item->qty){
            printf("ERR INSUFFICIENT %s\n", item->product->id);
            cart_close(store, cart);
            return ;
        }
        item = item->next;
    }

    printf("RECEIPT %s\n", cid);
    item = cart->items;
    int total = 0;
    int sub;
    while(item){
        int p = 100;
        if(store->promo.active){
            if(strcmp(store->promo.b, item->product->id) == 0){
                if(cart_qty_of(cart, store->promo.a) >= store->promo.n){
                    p = store->promo.percent;
                }
            }
        }
        sub = (item->product->price * item->qty * p + 50) / 100;
        if(p == 100){
            printf("  %s x%d @%d = %d\n", item->product->id, item->qty, item->product->price, sub);
        }
        else{
            printf("  %s x%d @%d *%d%% = %d\n", item->product->id, item->qty, item->product->price, p, sub);
        }

        total += sub;
        item = item->next;
    }
    printf("TOTAL %d\n", total);
    item = cart->items;
    int cost = 0;
    while(item){
        cost += product_take(item->product, item->qty);
        item = item->next;
    }
    printf("COST %d\n", cost);

    int need = total / 1000;
    int given = 0;
    int gifttotal = 0;
    for(int i = 0; i < need; i++){
        Product* best = NULL;
        Product* temp = store->products;
        while(temp){
            if(temp->price == -1 ||!temp->head){
                temp = temp->next;
            }
            else{
                if(!best || (temp->price - temp->head->cost) < (best->price - best->head->cost)) best = temp;
                temp = temp->next;
            }
        }
        if(!best) break;
        int c = product_take(best, 1);
        printf("GIFT %s @%d\n", best->id, c);
        gifttotal += c;
        given++;
    }

    if(!given) printf("GIFT none\n");
    else if(given < need) printf("GIFT_SHORT %d\n", need - given);

    printf("PROFIT %d\n", total - cost - gifttotal);
    store->revenue += total;
    store->cogs += cost;
    store->gift_cost += gifttotal;
    cart_close(store, cart);
}