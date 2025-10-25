#include "universe.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Universe {
    uint32_t rows;
    uint32_t cols;
    bool **grid;
    bool toroidal;
};

Universe *uv_create(uint32_t rows, uint32_t cols, bool toroidal) {

    Universe *u = malloc(sizeof(Universe));

    if (u == NULL) {
        return NULL;
    }

    u->rows = rows;
    u->cols = cols;
    u->toroidal = toroidal;

    u->grid = malloc(rows * sizeof(bool *)); // allocate memory for each row
    if (u->grid == NULL) {
        uv_delete(u);
        ;
        return NULL;
    }

    for (uint32_t i = 0; i < rows; i++) {
        u->grid[i] = calloc(cols, sizeof(bool)); // allocate memory for each column
        if (u->grid[i] == NULL) {
            for (uint32_t j = 0; j < i; j++) {
                free(u->grid[j]);
            }
            //free(u->grid);
            //free(u);

            uv_delete(u);

            return NULL;
        }
    }

    return u;
}

// deletuing and freeing the universe here

void uv_delete(Universe *u) {

    if (u
        == NULL) { //checking if the U pointer is NULL. if Null then return nothing. will avoid segfaults hopefully
        return;
    }

    for (uint32_t i = 0; i < u->rows; i++) {

        free(u->grid[i]); //freeing the values INSIDE OF the grid
    }

    free(u->grid); //freeing the grid after
    free(u); //free the universe pointer
}

// returning the number of rows in the universe here

uint32_t uv_rows(Universe *u) {

    if (u == NULL) { //checking if the pointer is null, (error handler) to avoid segfaults

        return 0; //have to return 0 here because the uv_rows() func is uint type so I have to return a number not just return;
    }

    return u->rows; //accessing the struct here and returning the rows
}

// returning # of columns here

uint32_t uv_cols(Universe *u) {

    if (u == NULL) { // error handler if the u pointer is NULL

        return 0; //returing 0 because uint type function
    }

    return u->cols; //accessing struct to return the coliumns
}

// set a specific cell to be alive

void uv_live_cell(Universe *u, uint32_t r, uint32_t c) {

    if (u == NULL) {
        return; //return if u is null (because void)
    }

    if (r >= u->rows || c >= u->cols) { //check if cell is inside bounds
        return;
    }

    u->grid[r][c] = true; //setting cell to be alive
}

// set a specific cell to die
void uv_dead_cell(Universe *u, uint32_t r, uint32_t c) {

    if (u == NULL) {
        return; //return if u is null (because void)
    }

    if (r >= u->rows || c >= u->cols) { //check if cell is inside bounds
        return;
    }

    u->grid[r][c] = false; //setting cell to be dead
}

// returns true if cell alive, false if dead

bool uv_get_cell(Universe *u, uint32_t r, uint32_t c) {

    if (u == NULL) { //check if u pointer is valide
        return false;
    }

    if (r >= u->rows || c >= u->cols) { //check if in bounds
        return false;
    }

    return u->grid[r][c]; //returns the state of cell here
}

bool uv_populate(Universe *u, FILE *infile) {
    uint32_t rows, cols;

    if (!u || !infile) {
        return false;
    }

    while (fscanf(infile, "%d %d", &rows, &cols) == 2) {
        if (rows >= u->rows || cols >= u->cols) {
            return false;
        }
        //printf("Populating cell at row %d and col %d\n", rows, cols);
        uv_live_cell(u, rows, cols);
    }
    return true;
}

// return how many "alive" cells there are neighboring the specified cell

uint32_t uv_census(Universe *u, uint32_t r, uint32_t c) {

    uint32_t num_neighbors = 0; //counting var

    uint32_t row_indices[8] = { -1, -1, -1, 0, 0, 1, 1, 1 }; //row indices of surrounding cells
    uint32_t col_indices[8] = { -1, 0, 1, -1, 1, -1, 0, 1 }; //column indices of surroundingc cells

    for (uint32_t i = 0; i < 8; i++) {

        uint32_t current_row = r + row_indices[i];
        uint32_t current_col = c + col_indices[i];

        if (!u->toroidal) {

            if (current_row >= 0 && current_row < u->rows && current_col >= 0
                && current_col < u->cols) {

                if (u->grid[current_row][current_col]) { //if alv
                    num_neighbors++; //increment
                }
            }

        } else {

            current_row = (current_row + u->rows) % u->rows;
            current_col = (current_col + u->cols) % u->cols;

            if (u->grid[current_row][current_col]) {
                num_neighbors++;
            }
        }
    }

    return num_neighbors;
}

void uv_print(Universe *u, FILE *outfile) {

    if (u == NULL || outfile == NULL) { //checking if the pointers are null. (error handling)
        printf("ErRRor\n");
        return; //just a return because void func
    }

    for (uint32_t r = 0; r < u->rows; r++) { //iterating through all of the rows

        for (uint32_t c = 0; c < u->cols; c++) { //iterating through all of the cols

            if (u->grid[r][c]) { //if alive print here

                fputc('o', outfile);

            } else { //else its dead so print a '.'

                fputc('.', outfile);
            }
        }

        fputc('\n', outfile); //newline after each iter.
    }
    ///printf("Universe print successful\n");//
}
