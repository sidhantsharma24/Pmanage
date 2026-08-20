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
    vault_init(&vault); // Initialize the vault structure. vault_init(0x7ffee3b5c8a0)

    printf("Vault initialized with capacity: %d\n", vault.capacity); // should print 8

    return 0;
}