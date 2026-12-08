#include <stdio.h>
#include <stdlib.h>

/* Part 1 answers
    test:  186276
    input: 273992372

   Part 2 answsers 
    test: 193050
    input: 100606968
*/

#define MAX_ID 1000

void copy_array(int *dest, const int* src, int n)
{
    for(int i = 0; i < n; i++){
        dest[i] = src[i];
    }
}



void part01(int* count, int n)
{
    // Find three most frequent 
    int mostCommonId[3] = {0};
    for(int i = 0; i < 3; i++){
        int index = 0;
        int max = count[0];
        for(int j = 1; j < n; j++){
            if(count[j] > max){
                max = count[j];
                index = j;
            }
        }
        mostCommonId[i] = index;
        count[index] = 0;
    }

    long product = mostCommonId[0] * mostCommonId[1] * mostCommonId[2];
    printf("Part 1 Three Most Frequent\n%5d %5d %5d\n", mostCommonId[0], mostCommonId[1], mostCommonId[2]);
    printf("Part 1 product: %ld\n\n", product);
}

void part02(int *count, int n)
{
    // Find three least frequent 
    int leastCommonId[3] = {0};
    for(int i = 0; i < 3; i++){
        int index = 0;
        int min = count[0];
        for(int j = 1; j < n; j++){
            if(min == 0 || (count[j] < min && count[j] > 0)){
                min = count[j];
                index = j;
            }
        }
        leastCommonId[i] = index;
        count[index] = 0;
    }

    long product = leastCommonId[0] * leastCommonId[1] * leastCommonId[2];
    printf("Part 2 Three Least Frequent\n%5d %5d %5d\n", leastCommonId[0], leastCommonId[1], leastCommonId[2]);
    printf("Part 2 product: %ld\n", product);
}

int main(int argc, char **argv)
{
    if(argc < 2){
        printf("Usage %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fptr = fopen(argv[1], "r");
    if(fptr == NULL){
        printf("[ERROR] opening file: %s\n", argv[1]);
        return 1;
    }

    int frequency[MAX_ID];
    for(int i = 0; i < MAX_ID; i++){
        frequency[i] = 0;
    }

    int id;
    while(fscanf(fptr, "%d", &id) == 1){
        //printf("%d\n", id);
        frequency[id]++;
    }

    // Copy data because part 1 zeros out most frequent and 
    // we need the original frequency count data for part 2
    int dupCount[MAX_ID];
    copy_array(dupCount, frequency, MAX_ID);
    part01(dupCount, MAX_ID);

    // Part 2: find least common ids
    // don't really need a copy here, but let's perserve the original 
    // in case it's needed for debugging
    copy_array(dupCount, frequency, MAX_ID);    
    part02(dupCount, MAX_ID);
    return 0;
}