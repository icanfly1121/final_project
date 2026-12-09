#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands.h"

int main(){
    Store store;
    store_init(&store);
    char line[140];

    while(fgets(line, sizeof(line), stdin) != NULL){
        char* cmd = strtok(line, " \r\n");
        if(cmd == NULL) continue;
        char* a1 = strtok(NULL, " \r\n");
        char* a2 = strtok(NULL, " \r\n");
        char* a3 = strtok(NULL, " \r\n");
        char* a4 = strtok(NULL, " \r\n");

        if(strcmp(cmd, "IMPORT") == 0){
            cmd_import(&store, a1);
        }
        else if(strcmp(cmd, "PRICE") == 0){
            cmd_price(&store, a1, atoi(a2));
        }
        else if(strcmp(cmd, "PROMO") == 0){
            cmd_promo(&store, a1, atoi(a2), a3, atoi(a4));
        }
        else if(strcmp(cmd, "CART") == 0){
            cmd_cart(&store, a1);
        }
        else if(strcmp(cmd, "ADD") == 0){
            cmd_add(&store, a1, a2, atoi(a3));
        }
        else if(strcmp(cmd, "CHECKOUT") == 0){
            cmd_checkout(&store, a1);
        }
        else if(strcmp(cmd, "QUERY") == 0){
            cmd_query(&store, a1);
        }
        else if(strcmp(cmd, "REPORT") == 0){
            cmd_report(&store);
        }
        else if(strcmp(cmd, "SAVE") == 0){
            cmd_save(&store, a1);
        }
        else if(strcmp(cmd, "LOAD") == 0){
            cmd_load(&store, a1);
        }
        else if(strcmp(cmd, "QUIT") == 0){
            store_free(&store);
            printf("BYE\n");
            return 0;
        }
    }

    store_free(&store);
    return 0;
}