/*
    Part 2
        test 1: 32
        test 2: 33
        test 3: 55 
        test 4: 103
        input : ?
*/

#include <stdio.h>
#include <stdlib.h>


#define BUFFER_SIZE 1024 
#define COLOR_COUNT 6


typedef enum {
    RED = 0, 
    ORANGE, 
    YELLOW, 
    GREEN, 
    BLUE, 
    VIOLET, 
    INVALID_COLOR
} Color_t;


/* Original part 1 solution used this lookup table
   Travel waypoints repeat in a one way cycle because robot 
   only moves forward along the sequence. It cannot travel backward.
   v -> r (1)
const int cost[COLOR_COUNT][COLOR_COUNT] = {
     r  o  y  g  b  v
r   {6, 1, 2, 3, 4, 5},
o   {5, 6, 1, 2, 3, 4},
y   {4, 5, 6, 1, 2, 3},
g   {3, 4, 5, 6, 1, 2},
b   {2, 3, 4, 5, 6, 1},
v   {1, 2, 3, 4, 5, 6}
};

*/


Color_t char_to_color(char ch) {
    switch (ch) {
        case 'r': case 'R': return RED;
        case 'o': case 'O': return ORANGE;
        case 'y': case 'Y': return YELLOW;
        case 'g': case 'G': return GREEN;
        case 'b': case 'B': return BLUE;
        case 'v': case 'V': return VIOLET;
        default:            return INVALID_COLOR;
    }
}


int main(int argc, char **argv)
{
    if(argc < 2){
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fptr = fopen(argv[1], "r");
    if(fptr == NULL){
        fprintf(stderr, "[ERROR] file open failure: %s\n", argv[1]);
        return 1;
    }


    char inBuffer[BUFFER_SIZE];             // input character data
    Color_t current = RED;                      // we always start at red
    long total1 = 0;
    
    size_t bytes_read;

    while((bytes_read = fread(inBuffer, 1, BUFFER_SIZE, fptr)) > 0){
        for(size_t i = 0; i < bytes_read; i++){
            Color_t dest = char_to_color(inBuffer[i]);
            if(dest == INVALID_COLOR){
                continue;
            }

            /*  One-way cycle math formula 
                ((destination - current) + offset) % color count + 1
               
                When destination < current, most negative number could be COLOR_COUNT - 1
                Need positive number before performing modulus operation
                a.  violet -> red should be 1
                    (0-5) + 5 % 6 is 0 but should be 1  (off by 1)
                b.  blue -> red should be 2
                    (0-4) + 5 % 6 is 1 but should be 2  (off by 1)
                c.  green -> red should be 3
                    (0-3) + 5 % 6 is 2 but should be 3  (off by 1)
                d.  yellow -> red should be 4 
                    (0-2) + 5 % 6 is 3 but should be 4  (off by 1)
                e.  organge -> read should be 5 
                    (0-1) + 5 % 6 is 4 but should be 5  (off by 1)

                When destination > current
                f.  red -> orange
                    (1-0) + 5 % 6 is 0 but should be 1  (off by 1)
                g.  red -> yellow
                    (2-0) + 5 % 6 is 1 but should be 2  (off by 1)
                h.  red -> green
                    (3-0) + 5 % 6 is 2 but should be 3  (off by 1)

                When destination = current 
                i.  red -> red 
                    (0-0) + 5 % 6 is 5 but shold be 6   (off by 1)
                
               Add 1 to result of modulus to avoid the off by 1 error
            */
            int distance = ((int)dest - current + COLOR_COUNT-1) % COLOR_COUNT + 1;
            total1 += distance;
            current = dest;
        }
    }


    printf("Part 01: %ld\n", total1);
   
    fclose(fptr);
    return 0;
}

