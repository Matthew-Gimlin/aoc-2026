#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <getopt.h>

#define NUM_IDS 1000
#define BUFFER_LEN 64

static int id_frequences[NUM_IDS] = {0};

static long most_common_product(void) {
    int id1 = -1, id2 = -1, id3 = -1;
    int max1 = -1, max2 = -1, max3 = -1;
    for (int id = 0; id < NUM_IDS; id++) {
        int frequency = id_frequences[id];
        if (frequency >= max1) {
            id3 = id2;
            max3 = max2;
            id2 = id1;
            max2 = max1;
            id1 = id;
            max1 = frequency;
        } else if (frequency >= max2) {
            id3 = id2;
            max3 = max2;
            id2 = id;
            max2 = frequency;
        } else if (frequency >= max3) {
            id3 = id;
            max3 = frequency;
        }
    }
    return id1 * id2 * id3;
}

static int least_common_product(void) {
    int id1 = -1, id2 = -1, id3 = -1;
    int min1 = INT_MAX, min2 = INT_MAX, min3 = INT_MAX;
    for (int id = 0; id < NUM_IDS; id++) {
        int frequency = id_frequences[id];
        if (frequency == 0) {
            continue;
        } else if (frequency <= min1) {
            id3 = id2;
            min3 = min2;
            id2 = id1;
            min2 = min1;
            id1 = id;
            min1 = frequency;
        } else if (frequency <= min2) {
            id3 = id2;
            min3 = min2;
            id2 = id;
            min2 = frequency;
        } else if (frequency <= min3) {
            id3 = id;
            min3 = frequency;
        }
    }
    return id1 * id2 * id3;
}

static void count_ids(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        printf("cannot open %s\n", filename);
        exit(1);
    }
    char buffer[BUFFER_LEN];
    while (fgets(buffer, BUFFER_LEN, f) != NULL) {
        int id = strtol(buffer, NULL, 10);
        id_frequences[id]++;
    }
    fclose(f);
}

int main(int argc, char** argv) {
    int is_most = 1;
    int opt;
    while ((opt = getopt(argc, argv, "ml")) != -1) {
        switch (opt) {
            case 'm':
                is_most = 1;
                break;
            case 'l':
                is_most = 0;
                break;
            default:
                exit(1);
        }
    }
    if (optind + 1 != argc) {
        printf("usage: %s [-m] [-l] file\n", argv[0]);
        exit(1);
    }
    count_ids(argv[optind]);
    long product;
    if (is_most) product = most_common_product();
    else product = least_common_product();
    printf("%ld\n", product);
    return 0;
}
