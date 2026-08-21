/**
 * Main.c structure:
    * Initialize vault
    * Load existing or create new vault.
    * show menu
    * react to user choice
    * save vault
    * clean up memory
 */

#include "vault.h"
#include <stdio.h>

int main(void) {

    Vault vault; // suppose address is 0x7ffee3b5c8a0
    
    // Initialize the vault structure. vault_init(0x7ffee3b5c8a0)
    if (vault_init(&vault) != 0)  
    {
        fprintf(stderr, "Failed to initialize vault\n");
        return 1;
    }

    printf("Vault initialized with capacity: %d\n", vault.capacity); // should print 8

    //Initialize an Entry structure
    Entry entry;
    if (vault_add(&vault, &entry) != 0) 
    {
        fprintf(stderr, "Failed to add entry to vault\n");
        return 1;
    }

    printf("Entry added. Vault count: %d\n", vault.count); // should print 1

    return 0;
}