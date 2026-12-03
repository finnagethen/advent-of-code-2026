#include <stdint.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

struct id {
    int value, count;
};

int comp(const void* a, const void* b) {
    return (((struct id*)a)->count - ((struct id*)b)->count);
}

int main() {
    const char* filename = "src/input.txt";
    
    // Open the file and read it's input.
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: %s", strerror(errno));
        return errno;
    }

#define MAX_ID_SIZE 1024
    struct id ids[MAX_ID_SIZE];
    int id_to_idx[MAX_ID_SIZE];
    memset(id_to_idx, -1, MAX_ID_SIZE * sizeof(int)); // -1 = uninitilalited
    int id;
    int idx = 0;
    while (fscanf(file, "%d\n", &id) != EOF) {
        if (id >= MAX_ID_SIZE) {
            printf("Ids are to big.\n"); exit(1);
        }

        if (id_to_idx[id] == -1) {
            ids[idx] = (struct id){
                .value = id,
                .count = ids[idx].count + 1
            };
            id_to_idx[id] = idx++;
        }
        else {
            int i = id_to_idx[id];
            ids[i] = (struct id){
                .value = id,
                .count = ids[i].count + 1
            };

        }

    }
    
    qsort(ids, idx, sizeof(struct id), comp);
    printf("%d, %d, %d\n", ids[0].value, ids[1].value, ids[2].value);
    fclose(file);
    return 0;
}
