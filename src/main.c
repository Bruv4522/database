#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

struct Entry {
    char* key;
    char* value;
};

struct Database {
    struct Entry* entries;
    size_t length;
    size_t capacity;
};

void db_init(struct Database* db) {
    db->entries = NULL;
    db->length = 0;
    db->capacity = 0;

    printf("DB initialized\n");
}

bool db_reserve(struct Database* db, size_t capacity) {
    size_t bytes = sizeof(struct Entry) * capacity;
    struct Entry* entry = malloc(bytes);

    if (entry == NULL) {
        return false;
    }

    db->entries = entry;
    db->capacity = capacity;

    printf("Reserved space for %zu entries (%zu bytes)\n", capacity, bytes);

    return true;
}

void db_free(struct Database* db) {
    free(db->entries);

    db->capacity = 0;
    db->length = 0;
    db->entries = NULL;

    printf("Freed database\n");
}

int main() {
    struct Database db;
    
    db_init(&db);
    
    if (!db_reserve(&db, 1)) {
        printf("Allocation failed");
        return 1;
    }

    db_free(&db);
}
