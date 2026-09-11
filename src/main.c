/**
 * Main.c structure:
    * Initialize vault
    * Load existing or create new vault.
    * show menu
    * react to user choice
    * save vault
    * clean up memory

 * main()
  |
  +--> vault_init()
  |
  +--> vault_load()
  |
  +--> user modifies vault
  |
  +--> vault_save()
  |
  +--> vault_free()
 */

#include "vault.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int main(void) {

    Vault vault; 

    if (vault_init(&vault) != 0)  
    {
        fprintf(stderr, "[!] main.c: Failed to initialize vault\n");
        return 1;
    }

    if (vault_load(&vault, "vault.dat") != 0)
    {
        printf("[!] main.c: Vault not found. Creating an empty vault...\n");
    }

    //  Later:
    //  Show_menu()
    //  process user commands

    if (vault_save(&vault, "vault.dat") != 0)
    {
        fprintf(stderr, "Failed to save vault.\n");
        vault_free(&vault);
        return 1;
    }

    vault_free(&vault);

    return 0;
}