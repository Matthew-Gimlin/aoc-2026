#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#define NUM_WAYPOINTS 6

enum {
    RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET,
};

static long waypoint_totals[NUM_WAYPOINTS] = {0};
static long program_len = 0;

static int char_to_waypoint(char c) {
    switch (c) {
        case 'r': return RED;
        case 'o': return ORANGE;
        case 'y': return YELLOW;
        case 'g': return GREEN;
        case 'b': return BLUE;
        case 'v': return VIOLET;
        default: return -1;
    }
}

static long waypoint_distance(int from, int to) {
    if (to <= from) return to - from + NUM_WAYPOINTS;
    return to - from;
}

static long compute_distance(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", filename);
        exit(1);
    }
    long distance = 0;
    int curr = RED, next;
    int c;
    while ((c = fgetc(f)) != EOF) {
        next = char_to_waypoint(c);
        if (next < 0) continue;
        distance += waypoint_distance(curr, next);
        curr = next;
    }
    fclose(f);
    return distance;
}

static void count_waypoints(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", filename);
        exit(1);
    }
    int c;
    while ((c = fgetc(f)) != EOF) {
        int waypoint = char_to_waypoint(c);
        if (waypoint < 0) continue;
        waypoint_totals[waypoint]++;
        program_len++;
    }
    fclose(f);
}

static long compute_rearranged_distance(const char* filename) {
    count_waypoints(filename);
    long distance = 0;
    int curr = RED, next;
    while (program_len-- > 0) {
        for (int i = curr + NUM_WAYPOINTS; i > curr; i--) {
            next = i % NUM_WAYPOINTS;
            if (waypoint_totals[next] > 0) break;
        }
        waypoint_totals[next]--;
        distance += waypoint_distance(curr, next);
        curr = next;
    }
    return distance;
}

int main(int argc, char** argv) {
    int rearrange = 0;
    int opt;
    while ((opt = getopt(argc, argv, "r")) != -1) {
        switch (opt) {
            case 'r':
                rearrange = 1;
                break;
            default:
                return 1;
        }
    }
    if (optind + 1 != argc) {
        fprintf(stderr, "usage: %s [-r] input\n", argv[0]);
        return 1;
    }
    long distance;
    if (rearrange) distance = compute_rearranged_distance(argv[optind]);
    else distance = compute_distance(argv[optind]);
    printf("%ld\n", distance);
    return 0;
}
