/*  Part 1 answers
        oneSquare/test*.txt     1 
        twoSquare/test*.txt     2 
        test5.txt               5
        test30.txt              30 
        input.txt               405
*/

#include <stdio.h>
#include <stdbool.h>

#define TREE '#'
#define GROUND '.'
#define NOT_FOUND -1

typedef struct {
    int row;
    int col;
} location;

typedef struct {
    location topLeft;
    location topRight;   
} corners;

bool get_grid_dimensions(FILE *fp, int *rows, int *cols){
    int r = 0;
    int c = 0;
    int currentCol = 0;
    int ch;

    while((ch = fgetc(fp)) != EOF){
        if(ch == '\r'){
            continue;           // ignore windows carriage returns 
        }

        if(ch == '\n'){
            if(r == 0){
                c = currentCol;     // first row column count
            } 
            else if(currentCol != c && currentCol > 0){
                fprintf(stderr, "[ERROR], row: %d, columns: %d, expected: %d\n", r, currentCol, c);
                return false;
            }

            // Only increase row count if line consists of more than just a newline character
            if(currentCol > 0){
                r++;
            }
            else{
                fprintf(stderr, "[WARNING] row: %d contains only newline character\n", r);
            }

            currentCol = 0;
        }
        else {
            currentCol++;
        }
    }

    // Handle the last line if the file does not end with a '\n' 
    if(currentCol > 0){
        if(r == 0){         // grid with only one row
            c = currentCol;
        }
        else if(currentCol != c){
            fprintf(stderr, "[ERROR], row: %d, columns: %d, expected: %d\n", r, currentCol, c);
            return false;
        }
        r++;
    }

    *rows = r;
    *cols = c;
    return (r > 0 && c > 0);
}

void load_grid(FILE *fp, int rows, int cols, char grid[rows][cols]){
    rewind(fp);         // reset file pointer back to the start 
    int r = 0;
    int c = 0;
    int ch;
    while((ch = fgetc(fp)) != EOF && r < rows){
        if(ch == '\r' || ch == '\n'){
            continue;
        }

        grid[r][c] = (char)ch;
        c++;
        if(c == cols){
            c = 0;
            r++;
        }
    }
}

void print_grid(int rows, int cols, char grid[rows][cols]){
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < cols; c++){
            printf("%c", grid[r][c]);
        }
        printf("\n");
    }
}

int count_matches(const corners* square, int rows, int cols, char grid[rows][cols]){
    int leftCol = square->topLeft.col;
    int rightCol = square->topRight.col;
    int side = rightCol - leftCol;
    int bottomRow = square->topLeft.row + side;

    if(bottomRow >= rows){
        return 0;
    }

    if(grid[bottomRow][leftCol] == TREE && grid[bottomRow][rightCol] == TREE){
        return 1;
    }

    return 0;
}

int count_squares(int rows, int cols, char grid[rows][cols]){
    int numSquares = 0;

    for(int r = 0; r < rows-1; r++){
        for(int c1 = 0; c1 < cols-1; c1++){
            if(grid[r][c1] != TREE){
                continue;
            }

            for(int c2 = c1+1; c2 < cols; c2++){
                if(grid[r][c2] == TREE){
                    corners square = {
                        .topLeft = {r, c1},
                        .topRight = {r, c2}
                    };

                    numSquares += count_matches(&square, rows, cols, grid);
                }
            }
        }
    }

    return numSquares;
}

int main(int argc, char **argv){
    if(argc < 2){
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fptr = fopen(argv[1], "r");
    if(fptr == NULL){
        fprintf(stderr, "[ERROR] failed to open file: %s\n", argv[1]);
        return 1;
    }

    int rows = 0;
    int cols = 0;
    if(!get_grid_dimensions(fptr, &rows, &cols)){
        fprintf(stderr, "[ERROR] terminating due to grid dimensions\n");
        fclose(fptr);
        return 1;
    }

    //printf("Grid dimensions, rows: %d, cols: %d\n", rows, cols);

    // Define variable length array 
    char grid[rows][cols];
    load_grid(fptr, rows, cols, grid);
    //print_grid(rows, cols, grid);

    int part01 = count_squares(rows, cols, grid);

    printf("\nPart 01: %d\n", part01);
    fclose(fptr);

    return 0;
}