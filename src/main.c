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
    
    /**
     * Just a little pointer flow explanation:
     * Initialize the vault structure. vault_init(0x7ffee3b5c8a0). 
     * This takes you to the thing which exists at 0x7ffee3b5c8a0. (check vault.h file).
     *  */ 
    if (vault_init(&vault) != 0)  
    {
        fprintf(stderr, "Failed to initialize vault\n");
        return 1;
    }

    printf("Vault initialized with capacity: %d\n", vault.capacity); // should print 8

    //Initialize an Entry structure
    Entry entry;
    if (vault_add(&vault, &entry) != 0) // same pointer logic as vault_init.
    {
        fprintf(stderr, "Failed to add entry to vault\n");
        return 1;
    }

    printf("Entry added. Vault count: %d\n", vault.count); // should print 1

    // Read the entry from vault
    size_t index = 0; // will be user defined.
    const Entry *read_entry = vault_read(&vault, index);
    
    if (read_entry == NULL)
    {
        fprintf(stderr, "Error: Selected item does not exist\n");
        return 1;
    }

    //debug
    //printf("Read entry: %s\n", read_entry->title); // should print "Google" when populated
    //printf("Read entry: %s\n", read_entry->username); // should print "john_doe" when populated
    //printf("Read entry: %s\n", read_entry->password); // should print "s3cr3t!" when populated
    return 0;
}