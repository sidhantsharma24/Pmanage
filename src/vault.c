#include "vault.h"
#include <stdlib.h>

//receive the vault structure to be initialized.
int vault_init (Vault *vault) 
{
    vault->entries = calloc(8, sizeof(Entry)); // allocate memory for 8 entries

    if (vault->entries == NULL)
    {
        return -1;
    }

    vault->count = 0;
    vault->capacity = 8;

    return 0;
    
}

// 
int vault_add(
    Vault *vault, // 1. receive the vault.
    const Entry *entry // 2. receive the entry to be added to the vault. const because we don't want to modify the entry being added.
)
{
    // 3. Check for space. If vault is full, return -1. Otherwise, dynamically expand the vault.
    if (vault->count >= vault->capacity)
    {
        
        Entry *new_entries = realloc(vault->entries, vault->capacity * 2 * sizeof(Entry));

        if (new_entries == NULL)
        {
            return -1; // 
        }

        vault->entries = new_entries;
        vault->capacity = 2 * vault->capacity;

        /**
         * Reminder for realloc utilization:
         * realloc is used to resize the memory block pointed to by the pointer.
         * You might be tempted to do: vault->entries = realloc(vault->entries, ...)
         * realloc can fail and return NULL. If you directly overwrite vault.entries = NULL
         * congratulations! you've now lost the pointer to our original allocation. MEMORY LEAKED !!!
         */
    }

    // 4. Add the entry to the vault.
        vault->entries[vault->count] = *entry; // The pointer now points to the newly allocated memory.
        vault->count++; 

    return 0;
}

const Entry *vault_read(const Vault *vault, size_t index)
{
    if (index < vault->count)
    {
        return &vault->entries[index];
    }
    
    return NULL;
}

void vault_free(Vault *vault)
{
    free(vault->entries);
    vault->entries = NULL;
    vault->count = 0;
    vault->capacity = 0;
}