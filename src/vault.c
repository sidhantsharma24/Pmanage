#include "vault.h"
#include <stdlib.h>

int vault_init (Vault *vault) 
{
    vault->entries = calloc(8, sizeof(Entry)); // allocate memory for 8 entries

    if (vault->entries == NULL)
    {
        return -1;
    }

    vault->count = 0;
    vault->capacity = 8; // fixed size for now, can be made dynamic later

    return 0;
}

int vault_add(
    Vault *vault, // 1. receive the vault.
    const Entry *entry // 2. receive the entry to be added to the vault. const because we don't want to modify the entry being added.
)
{
    // 3. Check for space. If vault is full, return -1. Otherwise, dynamically expand the vault.
    if (vault->count >= vault->capacity)
    {
        
        Entry *new_entries = realloc(
            vault->entries, 
            vault->capacity * 2 * sizeof(Entry));

        if (new_entries == NULL)
        {
            return -1;
        }

        vault->entries = new_entries;
        vault->capacity = 2 * vault->capacity;

    }

    // 4. Add the entry to the vault.
        vault->entries[vault->count] = *entry; // copy the entry to the vault
        vault->count++;
    
    
    return 0;
}

