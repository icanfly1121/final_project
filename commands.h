#ifndef COMMANDS_H
#define COMMANDS_H
#include "store.h"

void cmd_import(Store *store, char *filename);
void cmd_price(Store *store, char *pid, int price);
void cmd_promo(Store *store, char *a, int n, char *b, int percent);
void cmd_cart(Store *store, char *cid);
void cmd_add(Store *store, char *cid, char *pid, int qty);
void cmd_checkout(Store *store, char *cid);  
void cmd_query(Store *store, char *pid);
void cmd_report(Store *store);
void cmd_save(Store *store, char *filename);
void cmd_load(Store *store, char *filename);

#endif
