/*
    Part 2
        test 1: 32
        test 2: 33
        test 3: 55
        test 4: 103
        input : 6241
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


    int frequency[COLOR_COUNT] = {0};       // part 2 frequency count
    int waypointCount = 0;                  // total number of valid waypoints
  
    {
        char inBuffer[BUFFER_SIZE];             // input character data
        size_t bytes_read;

        while((bytes_read = fread(inBuffer, 1, BUFFER_SIZE, fptr)) > 0){
            for(size_t i = 0; i < bytes_read; i++){
                Color_t dest = char_to_color(inBuffer[i]);
                if(dest == INVALID_COLOR){
                    continue;
                }
                waypointCount++;
                frequency[dest]++;
            }
        }
        fclose(fptr);
    }
   

    // Debug: print frequency count
    printf("\nFrequency Count\n%5c %5c %5c %5c %5c %5c\n", 'r', 'o', 'y', 'g', 'b', 'v');
    for(size_t i = 0; i < COLOR_COUNT; i++){
        printf("%5d ", frequency[i]);
    }

    printf("\n\n");

    // Frequency count is complete, calculate max optimal distance for part 2.
    // We start at red and want to travel as far as possible 
    Color_t current = RED;                 
    int total2 = 0;

    while(waypointCount > 0){
        for(int step = 6; step >= 1; step--){

            Color_t next = (Color_t)((current + step) % COLOR_COUNT);
            
            if(frequency[next] > 0){
                // take the single step to 'next'
                total2 += step;
                frequency[next]--;
                waypointCount--;
                current = next;

                // use all cycles of current to current 
                if(frequency[current] > 0){
                    total2 += frequency[current] * COLOR_COUNT;
                    waypointCount -= frequency[current];
                    frequency[current] = 0;
                }
                break;
            }
        }
    }
    
    printf("Part 02: %d\n", total2);
    return 0;
}

