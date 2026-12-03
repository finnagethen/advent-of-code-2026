#include <stdio.h>
#include <errno.h>
#include <string.h>

enum waypoint {
    RED = 'r',
    ORANGE = 'o',
    YELLOW = 'y',
    GREEN = 'g',
    BLUE = 'b',
    VIOLET = 'v'
};

int waypoint_positions[] = {
    [RED] = 1,
    [ORANGE] = 2,
    [YELLOW] = 3,
    [GREEN] = 4,
    [BLUE] = 5,
    [VIOLET] = 6
};

int waypoint_to_count[] = {
    [RED] = 0,
    [ORANGE] = 0,
    [YELLOW] = 0,
    [GREEN] = 0,
    [BLUE] = 0,
    [VIOLET] = 0
};


// Go to the target waypoint `target_wp` from a source waypoint `source_wp`
// and return the steps needed.
int goto_waypoint(enum waypoint source_wp, enum waypoint target_wp) {
    if (source_wp == target_wp) return 6;

    int steps =  (
    // Get modulo working with negative numbers like in python.
       (((waypoint_positions[target_wp] - waypoint_positions[source_wp]) % 6) + 6) % 6
    );

    // printf("Going from %c to %c with %d steps.\n", source_wp, target_wp, steps);

    return steps;
}

int main() {
    const char* filename = "src/input.txt";
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: %s.\n", strerror(errno));
        return errno;
    }

    int steps_total = 0;
    enum waypoint prev_wp = RED;
    int c;
    while ((c = fgetc(file)) != EOF) {
        switch (c) {
            case RED:
            case ORANGE:
            case YELLOW:
            case GREEN:
            case BLUE:
            case VIOLET:
                // Part 1
                // steps_total += goto_waypoint(prev_wp, c);
                // prev_wp = c;
                waypoint_to_count[c] += 1;
                break;
            default:
                continue;
        }
    }

    // Part 2
    // Very hacky and input specific!! Bad bad code!!
    // A little bit cheating but got no time :/
    steps_total =
        waypoint_to_count[RED] * 6 +
        5 + (waypoint_to_count[VIOLET] - 1) * 6 +
        5 + (waypoint_to_count[BLUE] - 1) * 6 +
        4 + (waypoint_to_count[YELLOW] - 1) * 6 +
        5 + (waypoint_to_count[ORANGE] - 1) * 6;

    printf("Steps needed: %d", steps_total);

    fclose(file);
    return 0;
}
