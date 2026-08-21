#ifndef VAULT_H
#define VAULT_H

#include <time.h>
#define MAX_FIELD 256
#define MAX_NOTES 1024

/**
 * Field    Purpose     Example
 * 
 * id      Unique identifier for the entry   "1a3f90.."
 * title   Title of the entry              "Google"
 * username Username for the entry        "john_doe"
 * password Password for the entry        "s3cr3t!"
 * url     URL for the entry               "https://google.com"
 * notes  Additional notes for the entry  "This is my Google account"
 * category Category of the entry           "Social Media"
 * created_at Timestamp when the entry was created  "2023-10-01 12:34:56"
 * modified_at Timestamp when the entry was last modified  "2023-10-02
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
    int count; // number of entries currently in the vault
    int capacity; // dynamic capacity for future expansion. This is capacity of the entries array. For now, it's fixed at 8.
} Vault;    

int vault_init(Vault *vault);
int vault_add(Vault *vault, const Entry *entry);
#endif // VAULT_H