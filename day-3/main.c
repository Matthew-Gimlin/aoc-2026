#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <getopt.h>

#define TREE '#'
#define GROUND '.'

static char* forest = NULL;
static long forest_side_len = -1;

static void alloc_forest(const char* filename) {
    struct stat st;
    if (stat(filename, &st)) {
        fprintf(stderr, "cannot stat %s\n", filename);
        exit(1);
    }
    forest = malloc(st.st_size);
    if (!forest) {
        fprintf(stderr, "cannot malloc\n");
        exit(1);
    }
}

static void read_forest(const char* filename) {
    alloc_forest(filename);
    FILE* f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", filename);
        exit(1);
    }
    long i = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        switch (c) {
            case TREE:
            case GROUND:
                forest[i++] = c;
                break;
            case '\n':
                // only set on first row
                if (forest_side_len < 0) forest_side_len = i;
                break;
            default:
                break;
        }
    }
    fclose(f);
}

static inline int is_tree(long x, long y) {
    if (x < 0 || x >= forest_side_len) return 0;
    if (y < 0 || y >= forest_side_len) return 0;
    return forest[y * forest_side_len + x] == TREE;
}

static long count_squares1(void) {
    long squares = 0;
    for (long y = 0; y < forest_side_len - 1; y++) {
        for (long x = 0; x < forest_side_len - 1; x++) {
            if (!is_tree(x, y)) continue;
            int side_len;
            for (long dx = x + 1; dx < forest_side_len; dx++) {
                if (!is_tree(dx, y)) continue;
                side_len = dx - x;
                if (!is_tree(x, y + side_len)) continue;
                if (!is_tree(dx, y + side_len)) continue;
                squares++;
            }
        }
    }
    return squares;
}

static long count_squares2(void) {
    long squares = 0;
    for (long y = 0; y < forest_side_len - 1; y++) {
        for (long x = 0; x < forest_side_len - 1; x++) {
            if (!is_tree(x, y)) continue;
            int side_len_x, side_len_y;
            for (long dy = y; dy < forest_side_len; dy++) {
                for (long dx = x + 1; dx < forest_side_len; dx++) {
                    if (!is_tree(dx, dy)) continue;
                    side_len_x = dx - x;
                    side_len_y = dy - y;
                    if (!is_tree(x - side_len_y, y + side_len_x)) continue;
                    if (!is_tree(dx - side_len_y, dy + side_len_x)) continue;
                    squares++;
                }
            }
        }
    }
    return squares;
}

int main(int argc, char** argv) {
    int part = 2;
    int opt;
    while ((opt = getopt(argc, argv, "12")) != -1) {
        switch (opt) {
            case '1': part = 1; break;
            case '2': part = 2; break;
            default: return 1;
        }
    }
    if (optind + 1 != argc) {
        fprintf(stderr, "usage: %s [-1] [-2] input\n", argv[0]);
        return 1;
    }
    read_forest(argv[optind]);
    long squares;
    if (part == 1) squares = count_squares1();
    else if (part == 2) squares = count_squares2();
    printf("%ld\n", squares);
    free(forest);
    return 0;
}
