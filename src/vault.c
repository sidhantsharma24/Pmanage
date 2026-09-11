#include "vault.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#define MAX_ENTRIES 10000
#define INITIAL_CAPACITY 8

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

// receive vault and entry to be added to the vault.
int vault_add(Vault *vault, const Entry *entry)
{
    // 3. Check for space. If vault is full, return -1. Otherwise, dynamically expand the vault.
   
    if (vault->count >= vault->capacity)
    {
        size_t new_capacity;
        if (vault->capacity == 0)
        {
            new_capacity = INITIAL_CAPACITY;
        }
        else
        {
            new_capacity = vault->capacity * 2;
        }

        Entry *new_entries = realloc(vault->entries, new_capacity * sizeof(Entry));

        if (new_entries == NULL)
        {
            return -1;
        }

        vault->entries = new_entries;
        vault->capacity = new_capacity;

        /**
         * Reminder for realloc utilization:
         * realloc is used to resize the memory block pointed to by the pointer.
         * You might be tempted to do: vault->entries = realloc(vault->entries, ...)
         * realloc can fail and return NULL. If you directly overwrite vault.entries = NULL
         * congratulations! you've now lost the pointer to our original allocation. MEMORY LEAKED !!!
         */
    }

    // 4. Add the entry to the vault.
        vault->entries[vault->count] = *entry;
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

int vault_load(Vault *vault, const char *filename)
{
    FILE *file = fopen(filename, "rb");
    
    if (file == NULL)
    {
        fprintf(stderr, "[!] vault.c: Error reading vault or vault not found.\n");
        return -1;
    }

    size_t saved_count = 0;
    /* 1. Read the number of entries in the vault. */
    if (fread(&saved_count, sizeof(saved_count), 1, file) != 1)
    {
        fprintf(stderr, "[!] vault.c: Error reading vault count.\n");
        fclose(file);
        return -1;
    }
    /* 2. Check if the vault is too large. */
    if (saved_count > MAX_ENTRIES) 
    {
        fprintf(stderr, "[!] vault.c: Vault contains too many entries. Limit: %d\n", MAX_ENTRIES);
        fclose(file);
        return -1;
    }
    
    if (saved_count > SIZE_MAX / sizeof(Entry))
    {
        fprintf(stderr, "[!] vault.c: Invalid vault size.\n");
        fclose(file);
        return -1;
    }

    /* 3. Allocate temporary memory for the entries. */
    Entry *loaded_entries = NULL;
    if (saved_count > 0)
    {
        loaded_entries = malloc(saved_count * sizeof(Entry));

        if (loaded_entries == NULL)
        {
            fprintf(stderr, "[!] vault.c: Error allocating memory for loaded entries.\n");
            fclose(file);
            return -1;
        }
    }
    
    /* 4. Read the entries into the temporary memory. */

    if (fread(loaded_entries, sizeof(Entry), saved_count, file) != saved_count)
    {
        fprintf(stderr, "[!] vault.c: Error reading vault entries from binary file.\n");
        free(loaded_entries);
        fclose(file);
        return -1;
    }

    free(vault->entries);
    vault->entries = loaded_entries;
    vault->count = saved_count;
    vault->capacity = saved_count;
    
    fclose(file);
    return 0;
}

int vault_save(const Vault *vault, const char *filename)
{
    char temp_filename[256];
    
    int written = snprintf(temp_filename, sizeof(temp_filename),"%s.tmp",filename);

    if (written < 0 || (size_t)written >= sizeof(temp_filename))
    {
        fprintf(stderr, "[!] vault.c: Filename too long.\n");
        return -1;
    }
    
    FILE *file = fopen(temp_filename, "wb");

    if (file == NULL)
    {
        fprintf(stderr, "[!] vault.c: Error saving vault.\n");
        return -1;
    }

    /**
     * Fist, we write number of entries, aka, vault->count to the beginning of the file.
     * Why? vault_save() knows how many entries are there. The problem is, in future, vault_load() would not know that.
     * 
     * Imagine today:
        * Vault
        * |-- count = 3
        * |-- capacity = 4
        * |__ entries -> [Entry][Entry][Entry][Free] Save and progam exits. vault.count is 0 now
     * 
     * How does vault_load() know how much memory to read?
     * THEREFORE, WE NEED TO STORE ENTRY COUNT (vault->count) INSIDE THE FILE ITSELF.
     * 
     */

    if(fwrite(&vault->count, sizeof(vault->count), 1, file) != 1)
    {
        fprintf(stderr, "[!] vault.c: Error writing vault count.\n");
        fclose(file);
        remove(temp_filename);
        return -1;
    }

    if(fwrite(vault->entries, sizeof(Entry), vault->count, file) != vault->count)
    {
        fprintf(stderr, "[!] vault.c: Error exporting vault.\n");
        fclose(file);
        remove(temp_filename);
        return -1;
    }

    if (fclose(file) != 0)
    {
        fprintf(stderr, "[!] vault.c: Error closing file.\n");
        remove(temp_filename);
        return -1;
    }

    if (rename(temp_filename, filename) != 0)
    {
        fprintf(stderr, "[!] vault.c: Error replacing vault file.\n");
        remove(temp_filename);
        return -1;
    }
    return 0;
}

void vault_free(Vault *vault)
{
    free(vault->entries);
    vault->entries = NULL; 
    vault->count = 0;
    vault->capacity = 0;
}