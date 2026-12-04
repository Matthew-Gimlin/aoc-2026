#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <sys/stat.h>

static char* sequence = NULL;

static int is_color(char c) {
    return c == 'r' || c == 'o' || c == 'y' || c == 'g' || c == 'b' || c =='v';
}

static long count_instructions(const char* barcode, long barcode_len) {
    for (long count = 1; count < barcode_len; count++) {
        memset(sequence, '?', count);
        long collisions = 0;
        for (long i = 0; i < barcode_len; i++) {
            char barcode_color = barcode[i];
            char seq_color = sequence[i % count];
            if (barcode_color == '?') continue;
            else if (seq_color == '?') sequence[i % count] = barcode_color;
            else if (seq_color != barcode_color) collisions++;
        }
        if (collisions <= 0) return count;
    }
    return barcode_len;
}

static long file_size(const char* filename) {
    struct stat st;
    if (stat(filename, &st)) {
        fprintf(stderr, "cannot stat %s\n", filename);
        exit(1);
    }
    return st.st_size;
}

static long total_instructions(const char* filename, int ignore_newlines) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", filename);
        exit(1);
    }
    long size = file_size(filename);
    char* barcode = malloc(size);
    if (!barcode) {
        fprintf(stderr, "cannot malloc\n");
        exit(1);
    }
    sequence = malloc(size);
    if (!sequence) {
        fprintf(stderr, "cannot malloc\n");
        exit(1);
    }
    long barcode_len = 0;
    long total = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (is_color(c) || c == '?') barcode[barcode_len++] = c;
        else if (c == '\n' && !ignore_newlines) {
            total += count_instructions(barcode, barcode_len);
            barcode_len = 0;
        }
    }
    fclose(f);
    if (ignore_newlines) total = count_instructions(barcode, barcode_len);
    free(barcode);
    free(sequence);
    return total;
}

int main(int argc, char** argv) {
    int part = 1;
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
    long total = 0;
    if (part == 1) total = total_instructions(argv[optind], 0);
    if (part == 2) total = total_instructions(argv[optind], 1);
    printf("%ld\n", total);
    return 0;
}
