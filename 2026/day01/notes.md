# Advent of Code 2026 - Day 1: Dusty Shed 

Help the elves find the **six more types of things** they need to find and load on the train before it can depart. All the containers are labeled with the ID number of the type of thing they contain. The Elves have **a list of each container's ID number** but nobody knows what each ID actually means.

## Part 1 - Identify Three Most Common IDs

A group of Elves searching for the **contraptions, gizmos, and apparatuses** recall that they used to have a lot of these items. It's thought that maybe a faster way to find what they're looking for is to identify the three most common IDs in the list.

Example:

Given the list below, the three most common IDs are **76**, **57**, and **43**.  Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives **186276**).

```text
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
```

**Instructions**: Analyze your list of IDs. **What do you get if you multiply together the three IDs which appear most often?**


### Problem Solving Approach

- Read ID integer values from input list 
- Count the frequency of each ID 
- Search the frequency count for the three most frequent IDs 
- Calculate the product of the three most common 


### C Programming Decisions

#### Reading File Data

- Create a file named test.txt and copy/paste the given example data from the problem statement to the test.txt. 

- Create a file named input.txt and copy/paste the given input data from Advent of Code's **get your puzzle input** link. (Note: you must be logged into AOC.)

- Pass file name to program when running executable. e.g. `./a.out test.txt` 

- Use fscanf to read input data as integer values 


#### Frequency Count Data Structure

The simplest data structure for a frequency count is an array where the array index corresponds to the ID number. For example, suppose the range of possible ID values are 1, 2, 3, 4. We create a frequency array of 5 elements, all initialized to zero, as follows:

```c
int frequency[5] = {0};
```

When reading an ID value, such as 1, we increment frequency[1] by one: `frequency[1]++;`

We do have an unused array element at index 0, but that small amount of unused memory is not much waste to avoid the additional complexity of dealing with adding 1 to index values if we had used: ```int frequency[4]``` and then had to deal with index 0 representing the value for ID 1 and so on.

I am using this approach as my given input file has ID values that are a maximum of 3 digits, meaning they can range from 0 to 999. This requires an array size of 1000, with possibly many zero-count ID values, depending on my input. As this is a stand-alone solution, I am willing to accept the memory waste as a trade-off for coding a hash-map or other data structure that might take less space but requires more coding. 


#### Finding the Product of Three Most Common IDs 

We could sort the data, but then we need some structure that tracks both the frequency count and the index that corresponds to the ID value. To avoid this complication, my solution searches the frequency count three times to find the three largest counts.

- Create a negated array of size 3 to store the indices of the most common IDs
- Set product to 1
- for i from 0 to 2:
    - Search the frequency array to find the index of the largest positive count
    - Multiply product by that index (the ID number)
    - Negate the frequency count at that index so it is skipped in subsequent searches 
    - Store that index in negated[i]

- Loop through the negated array and restore each modified frequency count to its original positive value

- return product


## Part 2 - Find Three Least Common IDs

While the contraptions, apparatuses, and gizmos are loaded onto the train, the Elves need help looking for the remaining three types of things they need: **thingamabobs**, **thingamajigs**, and **screws**. 

This time we need to identify the **three least common** IDs in the list.

**What do you get if you multiply together the three IDs which appear least often?** 


### Part Two Algorithm 

We already have the frequency count data from Part 1, so the approach is identical except we search for the smallest non-zero counts instead of the largest.

- Create a negated array of size 3 to store the indices of the least common IDs
- Set product to 1
- for i from 0 to 2:
    - Search the frequency array to find the index of the smallest positive count
    - Multiply product by that index (the ID number)
    - Negate the frequency count at that index so it is skipped in subsequent searches 
    - Store that index in negated[i]

- Loop through the negated array and restore each modified frequency count to its original positive value

- return product



## Complexity Breakdown 

Analysis of code found in [main.c](main.c)

Let:

- N = Number of integers read from the input file 
- M = Size of idFrequency array (MAX_ID, which is fixed at 1000)
- K = Number of top/bottom elements to find (MOST_COMMON / LEAST_COMMON, fixed at 3)

| **Metric** | **General Big-O** | **Simplified Big-O** | **Reason** |
| --- | ---| --- | --- |
| **Runtime** | O(N + K x M) | **O(N)** | File reading scales linearly with input size N; searching the array happens a fixed number of times (K x M approx. 9000 operations). |
| **Space** | O(M + K) | **O(1)** | Only fixed-sized stack arrays (`idFrequency[1000]` and `negated[3]`) are allocated, regardless of how large the file gets. | 



## Runtime Analysis By Function 

- **`read_file` - O(N)**: Reads the file sequentially one integer at a time via `fscanf`, performing an O(1) array increment for each valid ID.

- **`find_max_index` - O(M)**: Performs a single pass across all M elements

- **`find_min_index` - O(M)**: Performs a single pass across all M elements.

- **`puzzle01` - O(K x M)**: Loops K times (`MOST_COMMON`), calling `find_max_index` (O(M)) on each pass, followed by a K-step cleanup loop (O(K)) to restore the negated signs.

- **`puzzle02` - O(K x M)**: Loops K times (`LEAST_COMMON`), calling `find_min_index` (O(M)) on each pass, followed by a K-step cleanup loop (O(K)) to restore the negated signs.


## Space Analysis 

- **Auxiliary Memory - O(1)**: Program allocates `int idFrequency[1000]` (approximately 4KB) in `main` and `int negated[3]` (12 bytes) inside `puzzle01` and `puzzle02`. 

- **Streaming Input**: Because `read_file` processes integers one by one from the file stream rather than loading the file into memory, even a file with 10 million IDs will still only use about 4KB of stack memory.


Note: Auxiliary memory (also called auxiliary space) is the extra or temporary memory allocated by an algorithm to solve a problem, excluding the memory used to hold the original input data itself.


## Solution Commentary

This programming solution is very similar to my original working solution submitted to AOC on day 1. The algorithm and file reading methods are the same. What has changed is the (1) addition of comments explaining the underlying assumptions and (2) refactoring functions. 

It has taken me significantly longer to analyze my solution than it did to generate the original AOC program. I have done so in an effort to improve my understanding of runtime and space complexity of my solution versus other possible choices. Also, it was a good opportunity to recognize missing error checks and document those things I explicitly and implicitly assumed when not implementing some error checking.

These puzzles are a fun challenge to solve with the only objective of getting a correct answer. I also appreciate that they provide a learning opportunity for me to review my work for its potential faults and improvements.



## Build and Run

Development Environment:

Operating system: Ubuntu 24.04 
gcc --version:  gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
C standard: GNU17 (-std-gnu17) - ISO C17 with GNU extensions


```bash 
gcc -dM -E -x c /dev/null | grep -E '__STDC_VERSION__|__STRICT_ANSI__'
#define __STDC_VERSION__ 201710L
```


The following flags were used to build and run. 

```bash 
gcc -Wall -Wextra -pedantic main.c 
./a.out test.txt
```
