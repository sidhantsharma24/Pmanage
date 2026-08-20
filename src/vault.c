#include "vault.h"
#include <stdlib.h>

void vault_init(Vault *vault) {
    vault->entries = calloc(8, sizeof(Entry)); // allocate memory for 8 entries
    vault->count = 0;
    vault->capacity = 8; // fixed size for now, can be made dynamic later
}
