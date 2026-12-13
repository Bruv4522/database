#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

#define DEBUG // comment this out in production

#ifdef DEBUG
    #define DEV_LOG(fmt, ...) printf("[DEV] " fmt "", ##__VA_ARGS__)
#else
    #define DEV_LOG(fmt, ...) ((void)0)
#endif

// Got the above code from the Google, pretty neat

struct Entry {
    char* key;
    char* value;
};

struct Database {
    struct Entry* entries;
    size_t length;
    size_t capacity;
};

char* db_strdup(const char* str) {
    size_t len = strlen(str) + 1;
    char* ptr = malloc((sizeof(char) * len));

    if (ptr == NULL) {
        DEV_LOG("strdup: Allocation failed\n");
        return ptr;
    }

    DEV_LOG("strdup: Allocation suceeded\n");
    DEV_LOG("Pointer address: %p\n", ptr);

    memcpy(ptr, str, len);
return ptr;
}

void db_init(struct Database* db) {
    db->entries = NULL;
    db->length = 0;
    db->capacity = 0;

    DEV_LOG("DB initialized\n");
}

bool db_reserve(struct Database* db, size_t capacity) {
    if (capacity <= db->capacity) {
        DEV_LOG("Already reserved enough memory\n");
        return true;
    }

    size_t bytes = sizeof(struct Entry) * capacity;
    struct Entry* entry = realloc(db->entries, bytes);

    if (entry == NULL) {
        return false;
    }

    db->entries = entry;
    db->capacity = capacity;

    DEV_LOG("Reserved space for %zu entries (%zu bytes)\n", capacity, bytes);

    return true;
}

int db_find(struct Database* db, const char* key) {
    for (size_t i = 0; i < db->length; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            DEV_LOG("Found key at index %d\n", i);

            return i;
        }
    }

    DEV_LOG("Key not found\n");

    return -1;
}

void db_free(struct Database* db) {
    free(db->entries);

    db->capacity = 0;
    db->length = 0;
    db->entries = NULL;

    DEV_LOG("Freed database\n");
}

int main() {
    struct Database db;
    
    db_init(&db);
    
    if (!db_reserve(&db, 1)) {
        printf("Allocation failed");
        return 1;
    }

    db_find(&db, "name");

    db_strdup("Hello world!");

    db_free(&db);
}
