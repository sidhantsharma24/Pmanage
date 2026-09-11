#ifndef VAULT_H
#define VAULT_H

#include <time.h>
#define MAX_FIELD 256
#define MAX_NOTES 1024

/**
 * Field                Example
 * 
 * id                   "1a3f90.."
 * title                "Google"
 * username             "john_doe"
 * password             "s3cr3t!"
 * url                  "https://google.com"
 * notes                "This is my Google account"
 * category             "Social Media"
 * created_at           "2023-10-01 12:34:56"
 * modified_at          "2023-10-02
 */

typedef struct  {
    char id[33]; // 32 hex characters + null terminator. 128 bits = 16 bytes = 32 hex characters  
    char title[MAX_FIELD];
    char username[MAX_FIELD];
    char password[MAX_FIELD];
    char url[MAX_FIELD];
    char notes[MAX_NOTES];
    char category[MAX_FIELD];
    time_t created_at;
    time_t modified_at;
    time_t last_accessed;   

} Entry;

typedef struct {
    Entry *entries; // pointer to dynamically allocated array of entries
    size_t count; // number of entries/items currently in the vault.
    size_t capacity; // Capacity of the vault.
} Vault; // This exists at the memory address 0x7ffee3b5c8a0 (example)    

int     vault_init(Vault *vault);
int     vault_add(Vault *vault, const Entry *entry);
const   Entry *vault_read(const Vault *vault, size_t index);
void    vault_free(Vault *vault);
int     vault_save(const Vault *vault, const char *filename);
int     vault_load(Vault *vault, const char *filename);
#endif // VAULT_H