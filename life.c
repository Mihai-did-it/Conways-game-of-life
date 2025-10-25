#include "universe.h"

#include <inttypes.h>
#include <ncurses.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DELAY 50000 //from the psuedo

#define OPTIONS "tsn:i:o:" //Options for the cases with Colons next to what needs to take input

struct Universe { //added struct here
    uint32_t rows;
    uint32_t cols;
    bool **grid;
    bool toroidal;
};

void ncurses_printer(Universe *u) {
    clear(); //clearing screen each time this is called
    for (uint32_t row = 0; row < u->rows; row++) {
        for (uint32_t col = 0; col < u->cols;
             col++) { //these loops allow for iteration through the rows and columns

            if (uv_get_cell(u, row, col)) { //this will only print a "o" if the cell is alive

                mvprintw(row, col, "o"); //pdf print
            }
        }
    }

    refresh();
    usleep(DELAY);
}

void uv_swap(
    Universe *universe_a, Universe *universe_b) { //this is a helper function to swap the universes

    for (uint32_t i = 0; i < universe_a->rows; i++) {
        for (uint32_t j = 0; j < universe_a->cols; j++) {

            bool temp = universe_a->grid[i][j]; //temp to hold element
            universe_a->grid[i][j] = universe_b->grid[i][j]; //inserting b element into a
            universe_b->grid[i][j] = temp; //temp inserted into B
        }
    }
}

int main(int argc, char *argv[]) {

    int opt = 0;

    bool is_toroidal = false;
    bool not_ncurses = false;

    uint32_t generation_total = 100;

    FILE *input_file = stdin;
    FILE *output_file = stdout;

    //printf("1\n");

    while ((opt = getopt(argc, argv, "tsn:i:o:"))
           != -1) { //while ((opt = getopt(argc, argv, OPTIONS)) != -1) {
        //printf("Value of opt: %c\n", opt);

        //printf("inside of get opt now\n");
        switch (opt) {

        case 't': is_toroidal = true; break;

        case 's': not_ncurses = true; break;

        case 'n': generation_total = atoi(optarg); break;

        case 'i': input_file = fopen(optarg, "r"); break;

        case 'o': output_file = fopen(optarg, "w"); break;

        default: break;
        }
    }

    uint32_t rows, cols;
    fscanf(input_file, "%d %d", &rows, &cols);

    Universe *universe_a = uv_create(rows, cols, is_toroidal); //creating the two universes here
    Universe *universe_b = uv_create(rows, cols, is_toroidal);

    uv_populate(universe_a, input_file); //populating the universe I created

    if (!not_ncurses) {

        initscr(); //initializing ncurser here
        curs_set(FALSE); //sets the cursor state to invisible
    }

    for (uint32_t generation = 0; generation < generation_total; generation++) {

        // Update the universe

        for (uint32_t row = 0; row < universe_a->rows; row++) { //iterating through the rows here
            for (uint32_t col = 0; col < universe_a->cols;
                 col++) { //iterating through the columns here

                uint32_t live_neighbors
                    = uv_census(universe_a, row, col); //census to check what cells are alive

                if (uv_get_cell(
                        universe_a, row, col)) { //getting the cells state at this row/column

                    if (live_neighbors < 2 || live_neighbors > 3) { //rule 1
                        uv_dead_cell(universe_b, row, col); // kills that cell

                    } else {

                        uv_live_cell(universe_b, row, col); //alive if 2 or 3 live neighbors
                    }
                } else {
                    if (live_neighbors == 3) { //if 3 live neighbors next to dead,
                        uv_live_cell(universe_b, row, col); //becomes alive
                    } else {
                        uv_dead_cell(universe_b, row, col); //otherwise killed
                    }
                }
            }
        }

        // Print the universe
        if (!not_ncurses) {
            clear(); //clear in order to clear screen //////MIGHT NOT NEED
            ncurses_printer(universe_a); //calling the printer here
        }

        // Swap the universes

        /*
          Universe *temp = universe_a;
          universe_a = universe_b;
          universe_b = temp;
          */

        uv_swap(universe_a, universe_b); //swapping the two universes here through a helper func()
    }

    if (!not_ncurses) {

        endwin(); //this will end the ncurses mode
    }

    uv_print(universe_a, output_file); //print final universe

    uv_delete(universe_a); //delete (freeing )
    uv_delete(universe_b); //deleting (freeing)

    fclose(input_file);

    fclose(output_file);

    return 0; ////
}
