# Advent of Code 2026 - Day 1: Dusty Shed 

Help the elves find the **six more types of things** they need to find and load on the train before it can depart. All the containers are labeled with the ID number of the type of thing they contain. The Elves have **a list of each cotainer's ID number** but nobody knows what each ID actually means.

## Part 1 - Identify Three Most Common IDs

A group of Elves searching for the **contraptions, gizmos, and apparatuses** recall that they used to have a lot of these items. It's thought that may a faster way to find what they're looking for is to identify the three most common IDs in the list.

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

When read an ID value, such as 1, we increment frequency[1] by one: `frequency[1]++;`

We do have an unused array element at index 0, but that small amount of unused memory is not much waste to avoid the additional complexity of dealing with adding 1 to index values if we had used: ```int frequency[4]``` and then had to deal with index 0 representing the value for ID 1 and so on.

I am using this approach as my given input file has ID values that are a maximum of 3 digits, meaning they can range from 0 to 999. This requires an array size of 1000, with possibly many zero-count ID values, depending on my input. As this is a stand-alone solution, I am willing to accept the memory waste as a trade-off for coding a hash-map or other data structure that might take less space but requires more coding. 


#### Finding the Product of Three Most Common IDs 

We could sort the data, but then we need some structure that tracks both the frequency count and the index that corresponds to the ID value. To avoid this complication, my solution searches the frequency count three time to find the three largest counts.

- Set product to 1
- Make temporary copy of frequency count array
- set loop count to 1
- do
    - Search copy to find the index of the largest count 
    - Multiply product by index of largest count (ID number)
    - set temporary copy at index of largest count to zero
- while loop count <= 3 

- print product




## Part Two - Find Three Least Common IDs

While the contraptions, apparatuses, and gizmos are loaded onto the train, the Elves need help looking for the remaining three types of things they need: **thingamabobs**, **thingamajigs**, and **screws**. 

This time we need to identify the **three least common** IDs in the list.

**What do you get if you multiply together the three IDs which appear least often?** 


### Part Two Algorithm 

We already have the frequency count data from part 1.

- Set product to 1
- Make temporary copy of frequency count array
- set loop count to 1
- do
    - Search copy to find the index of the smallest non-zero count. (Note: ID counts are zero for numbers not in the input.) 
    - Multiply product by index of smalle count (ID number)
    - set temporary copy at index of smallest count to zero
- while loop count <= 3 

- print product



### Build and Run

The following instructions were used to build and run. 

```bash 
gcc -Wall -Wextra -pedantic main.c 
./a.out test.txt
```