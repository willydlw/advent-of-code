/*  Part 2 answers
        oneSquare/test*.txt     1 
        sixSquare/test*.txt     6
        test5.txt               5
        test196.txt             196 
        input.txt               2433         
*/

#include <stdio.h>
#include <stdbool.h>

#define TREE '#'
#define GROUND '.'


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

bool is_tree(int r, int c, int rows, int cols, char grid[rows][cols]){
    if(r < 0 || r >= rows || c < 0 || c >= cols){
        return false;
    }

    return grid[r][c] == TREE;
}

/*  Vector Math 2D rotation

    Given Points P1(r1, c1) and P2(r2, c2)
        deltaR = r2 - r1
        deltaC = c2 - c1

    To turn a 90 degree right corner on a 2D grid and walk the exact same 
    distance to the third corner P3, swap deltaR and deltaC and negate one 
    of them.

    Turn 90 degrees clockwise (down/right):

    P3 = (r2 + deltaC, c2 - deltaR)
    P4 = (r1 + deltaC, c1 - deltaR)

    Note: turning counter-clockwise flips the signs fo -deltaC and +deltaR, 
    which builds the mirror-image square on the other side of edge P1, P2 

    Visual Example:

    P1 = (0,2) and P2 = (2,4)

        0   1   2   3   4
    0   .   .   #   .   .   P1 (0, 2)
    1   .   .   .   .   .   
    2   #   .   .   .   #   P4 (2,0) and P2 (2,4)
    3   .   .   .   .   .
    4   .   .   #   .   .   P3( 4,2)


    deltaR = r2 - r1 = 2 - 0 = 2
    deltaC = c2 - c1 = 4 - 2 = 2

    P3 = (r2 + deltaC, c2 - deltaR) = (2 + 2, 4 - 2) = (4, 2)
    P4 = (r1 + deltaC, c1 - deltaR) = (0 + 2, 2 - 2) = (2, 0)

    This method finds axis-aligned squares as well, deltaR = 0, deltaC = 0

*/

int count_all_squares(int rows, int cols, char grid[rows][cols]){
    // Create a list of all tree coordinates 
    location trees[rows * cols];
    int treeCount = 0;

    for(int r = 0; r < rows; r++){
        for(int c = 0; c < cols; c++){
            if(grid[r][c] == TREE){
                trees[treeCount].row = r;
                trees[treeCount].col = c;
                treeCount++;
            }
        }
    }

    int matches = 0; 

    // Try every ordered pair of distinct trees (P1 -> P2 as one directed edge)
    for(int i = 0; i < treeCount; i++){
        for(int j = 0; j < treeCount; j++){
            if(i == j){
                continue;
            }

            int r1 = trees[i].row;
            int c1 = trees[i].col;
            int r2 = trees[j].row;
            int c2 = trees[j].col;
            int dr = r2 - r1;
            int dc = c2 - c1;

            // Rotate vector (dr, dc) 90 degrees to find the other two corners 
            int r3 = r2 + dc;
            int c3 = c2 - dr;
            int r4 = r1 + dc;
            int c4 = c1 - dr;

            if( is_tree(r3, c3, rows, cols, grid) &&
                is_tree(r4, c4, rows, cols, grid)){
                    matches++;
            }
        }
    }

    // Each square is found once from each of its 4 directed edges 
    // We find the same square 4 times: P1 -> P2, P2 -> P3, P3 -> P4, P4 -> P1
    return matches / 4;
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

    printf("Grid dimensions, rows: %d, cols: %d\n", rows, cols);

    // Define variable length array 
    char grid[rows][cols];
    load_grid(fptr, rows, cols, grid);
    print_grid(rows, cols, grid);

    int part02 = count_all_squares(rows, cols, grid);

    printf("\nPart 02: %d\n", part02);
    fclose(fptr);

    return 0;
}