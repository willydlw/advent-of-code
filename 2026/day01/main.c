/*  Puzzle 1 answers
        test.txt:   186276
        input.txt:  273992372

    Puzzle 2 answers 
        test.txt:   193050 
        input.txt:  100606968
*/

#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_ID          1000
#define MOST_COMMON     3
#define LEAST_COMMON    3

/*  Description: finds the maximum positive value in idFrequency 
    and returns its array index.

    Parameters
        idFrequency: 
            array containing the frequency count of ID number 
            array index is the ID number
            array value is the frequency count 

        n: length of idFrequency array

    Assumptions: 
        idFrequency: 
            Not NULL. 
            At least one element is positive (or >= 0) so negated 
            entries are ignored.

        n >= 1

    Returns index location of maximum value stored in array.
    
    If more than one array location has the same maximum value, the index
    of the first one found is returned.
*/
int find_max_index(const int *idFrequency, int n){
    int maxval = idFrequency[0];
    int maxidx = 0;
    for(int i = 1; i < n; i++){
        if(idFrequency[i] > maxval ){
            maxval = idFrequency[i];
            maxidx = i;
        }
    }

    return maxidx;
}

/*  Description: finds the minimum positive value in idFrequency 
    and returns its array index.
    
    Parameters
        idFrequency: 
            array containing the frequency count of ID number 
            array index is the ID number
            array value is the frequency count 

        n: length of idFrequency array

    Assumptions: 
        idFrequency: 
            Not NULL.
            At least one element is positive (or >= 0) so negated 
            entries are ignored.
        n >= 1

    Returns index location of the minimum value stored in array. 

    A frequency count of zero means the ID was not in the input list and 
    a zero will not be considered a minimum value. The function will return 
    index 0 if the entire frequency array contains all zeros.
    
    If more than one array location has the same minimum value, the index
    of the first one found is returned.
*/

int find_min_index(const int *idFrequency, int n){
    int minidx = 0;
    int minval = INT_MAX;

    /*  The array will contain zeros where no ID values were counted. 
        We don't want to count a zero as a min frequency.
    */
    for(int i = 0; i < n; i++){
        if(idFrequency[i] > 0 && idFrequency[i] < minval){
            minval = idFrequency[i];
            minidx = i;
        }
    }

    return minidx;
}


/*  Description: Find the product of the MOST_COMMON IDs  

    Parameters:
        idFrequency: frequency count of IDs 
        n: length of idFrequency array 

    Assumptions:
        idFrequency not NULL. Zero count means ID was not in original input list.
        n >= 1
        MOST_COMMON >= 1 and <= n 
*/
long puzzle01(int *idFrequency, int n){
    int negated[MOST_COMMON] = {0};        
    
    // Find product of most common IDs
    printf("\nMost Common IDs\n");
    long product = 1;
    for(int i = 0; i < MOST_COMMON; i++){
        int maxIdx = find_max_index(idFrequency, n);

        printf("i: %d, maxIdx: %d\n", i, maxIdx);

        product *= (long)maxIdx;

        // negate the count of largest found to avoid counting it again as max
        idFrequency[maxIdx] *= -1;
        negated[i] = maxIdx;
    }

    // reverse the negated values to maintain the original frequency counts
    for(int i = 0; i < MOST_COMMON; i++){
        idFrequency[negated[i]] *= -1;
    }

    return product;
}



/*  Description: Find the product of the LEAST_COMMON IDs  

    Parameters:
        idFrequency: frequency count of IDs 
        n: length of idFrequency array 

    Assumptions:
        idFrequency not NULL. Zero count means ID was not in original input list.
        n >= 1
        LEAST_COMMON >= 1 and <= n 
*/
long puzzle02(int *idFrequency, int n){
    int negated[LEAST_COMMON] = {0};        // track the idFrequency indices negated

    printf("\nLeast Common IDs\n");

    long product = 1;
    for(int i = 0; i < LEAST_COMMON; i++){
        int minIdx = find_min_index(idFrequency, n);
        printf("i: %d, minIdx: %d\n", i, minIdx);

        product *= (long)minIdx;
        idFrequency[minIdx] *= -1;       // negate this so we don't find same min again
        negated[i] = minIdx;
    }


    // reverse the negated values 
    for(int i = 0; i < LEAST_COMMON; i++){
        idFrequency[negated[i]] *= -1;
    }

    return product;
}

/*  Description: 
        Opens and reads integers from input file.  
        Fills idFrequency with ID counts.

    Parameters:
        filename: name of file containing ID input
        idFrequency: output array of size MAX_ID mapping each ID (index) to its count value

    Requirements:
        Input file should contain whitespace separated integer data.
        idFrequency must be non-NULL with all elements initialized to zero.

    Returns true when all integers have been read and counted.
    Returns false for any file read errors.
*/
bool read_file(const char* filename, int* idFrequency){

    FILE *fptr = fopen(filename, "r");
    if(fptr == NULL){
        fprintf(stderr, "[ERROR] opening file: %s\n", filename);
        return false;
    }

    int id;
    while((fscanf(fptr, "%d", &id) == 1)){
        if(id >= 0 && id < MAX_ID){
            idFrequency[id]++;
        }
        else{
            fprintf(stderr, "[WARNING] out of bounds id value: %d\n", id);
        }
    }

    if(!feof(fptr)){
        fprintf(stderr, "[ERROR] EOF not reached\n");
        fclose(fptr);
        return false;
    }

    fclose(fptr);
    return true;
}


// Assumption: argv[1] is input file name
int main(int argc, char **argv)
{
    int idFrequency[MAX_ID] = {0};

    if(argc < 2){
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if(!read_file(argv[1], idFrequency)){
        fprintf(stderr, "[ERROR] terminating due to file read error\n");
        return 1;
    }


    // Find product of 3 most common ids
    long product1 = puzzle01(idFrequency, MAX_ID);

    // Find product of 3 least common ids 
    long product2 = puzzle02(idFrequency, MAX_ID);

    printf("\nPuzzle 1: %ld\n", product1);
    printf("Puzzle 2: %ld\n", product2);

    return 0;
}