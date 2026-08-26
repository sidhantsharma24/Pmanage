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
#include <string.h>
#include <stdlib.h>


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

    //debug
    printf("Vault initialized with capacity: %zu\n", vault.capacity); // should print 8 and %zu is format specifier for size_t variables
    printf("Entry added. Vault count: %zu\n", vault.count);
    //Initialize an Entry structure
    Entry entry;
    strcpy(entry.title, "Google");
    strcpy(entry.username, "johndoe23");
    strcpy(entry.password, "password123");
    
    if (vault_add(&vault, &entry) != 0) // same pointer logic as vault_init.
    {
        fprintf(stderr, "Failed to add entry to vault\n");
        vault_free(&vault);
        return 1;
    }

    printf("Entry added. Vault count: %zu\n", vault.count); // should print 1

    // Read the entry from vault
    size_t index = 0; // will be user defined.
    const Entry *read_entry = vault_read(&vault, index);

    
    if (read_entry == NULL)
    {
        fprintf(stderr, "Error: Selected item does not exist\n");
        return 1;
    }

    //debug
    printf("Read entry title: %s\n", read_entry->title); // should print "Google" when populated
    printf("Read entry username: %s\n", read_entry->username); // should print "johndoe23" when populated
    printf("Read entry password: %s\n", read_entry->password); // should print "password123" when populated

    //test 9 entries
    for(size_t i = 0 ; i < 9 ; i++)
    {
        if ( vault_add(&vault, &entry) != 0)
        {
            fprintf(stderr, "Failed to add entry\n");
            vault_free(&vault);
            return -1;
        }
        printf("After add %zu: count = %zu, capacity = %zu\n", i+1, vault.count, vault.capacity);
    }
    
    printf("Entry added. Vault count: %zu\n", vault.capacity);
    read_entry = vault_read(&vault, 9);
    printf("Entry 9 title: %s\n", read_entry->title);
    vault_free(&vault);
    return 0;
}