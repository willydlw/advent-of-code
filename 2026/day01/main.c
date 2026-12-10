/*  Puzzle 1 answers
        test.txt:   186276
        input.txt   273992372

    Puzzle 2 answers 
        test.txt:   193050 
        input.txt:  100606968
*/

#include <stdio.h>
#include <stddef.h>

#define MAX_ID 1000

/*  Parameters
        idFrequency: 
            array containing the frequency count of ID number 
            array index is the ID number
            array value is the frequency count 
            All array values >= 0. A zero value means this ID was not
            present in the input list.

        n: length of idFrequency array

    Assumptions: 
        arr: not NULL. All array values >= 0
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

/*  Parameters
        idFrequency: 
            array containing the frequency count of ID number 
            array index is the ID number
            array value is the frequency count 
            All array values >= 0. A zero value means this ID was not
            present in the input list.

        n: length of idFrequency array

    Assumptions: 
        arr: not NULL. All array values >= 0
        n >= 1

    Returns index location of the minimum value stored in array. 

    A frequency count of zero means the ID was not in the input list and 
    zeros will not be considered minimum values. The function will only 
    return a zero value if all array elements have zero values.
    
    If more than one array location has the same minimum value, the index
    of the first one found is returned.
*/

int find_min_index(const int *idFrequency, int n){
    int minidx = find_max_index(idFrequency, n);
    int minval = idFrequency[minidx];

    /*  The array will contain zeros where no ID values were counted. 
        We don't want to count a zero as a min frequency.
    */
    for(int i = 0; i < n; i++){
        if(idFrequency[i] != 0 && idFrequency[i] < minval){
            minval = idFrequency[i];
            minidx = i;
        }
    }

    return minidx;
}


/*  Parameters:
        source: input source of values to be copied to destination
        destination: output array 
        n: array length 

    Assumptions:
        destination: not NULL
        source: not NULL
        destination and source are length n 
        n >= 1
*/
void copy_array(int *destination, const int* source, int n){
    for(int i = 0; i < n; i++){
        destination[i] = source[i];
    }
}


/*  Parameters:
        idFrequency: idFrequency count of IDs 
        n: length of idFrequency array 
        numMostCommon: number of most common IDs (e.g. 3 - find three most common)

    Assumptions:
        idFrequency not NULL. Zero count means ID was not in original input list.
        n >= 1
        numMostCommon >= 1 and <= n 
*/
long puzzle01(const int *idFrequency, int n, int numMostCommon){
    // make temporary array copy to avoid changing the original frequency
    // count as we will destroy some of its values when numMostCommon > 1.
    int temp[n];
    copy_array(temp, idFrequency, n);

    // Find product of most common IDs
    int product = 1;
    for(int i = 0; i < numMostCommon; i++){
        int maxidx = find_max_index(temp, n);
        product *= maxidx;

        // zero out count to avoid finding same number as max value
        temp[maxidx] = 0;
    }

    return product;
}



/*  Parameters:
        idFrequency: idFrequency count of IDs 
        n: length of idFrequency array 
        numLeastCommon: number of least common IDs (e.g. 3 - find three least common)

    Assumptions:
        idFrequency not NULL. Zero count means ID was not in original input list.
        n >= 1
        numMostCommon >= 1 and <= n 
*/
long puzzle02(const int *idFrequency, int n, int numLeastCommon){
    int temp[n];
    copy_array(temp, idFrequency, n);

    int product = 1;
    for(int i = 0; i < numLeastCommon; i++){
        int minidx = find_min_index(temp, n);
        product *= minidx;
        temp[minidx] = 0;       // zero this so we don't find same min again
    }

    return product;
}


// Assumption: argv[1] is input file name
int main(int argc, char **argv)
{
    if(argc < 2){
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fptr = fopen(argv[1], "r");
    if(fptr == NULL){
        printf("[ERROR] opening file: %s\n", argv[1]);
        return 1;
    }

    int idFrequency[MAX_ID] = {0};
    int id;
    while((fscanf(fptr, "%d", &id) == 1)){
        if(id < MAX_ID){
            idFrequency[id]++;
        }
        else{
            fprintf(stderr, "[WARNING] out of bounds id value: %d\n", id);
        }
    }

    // Find product of 3 most common ids
    long product1 = puzzle01(idFrequency, MAX_ID, 3);

    // Find product of 3 least common ids 
    long product2 = puzzle02(idFrequency, MAX_ID, 3);

    printf("Puzzle 1: %ld\n", product1);
    printf("Puzzle 2: %ld\n", product2);

    return 0;
}