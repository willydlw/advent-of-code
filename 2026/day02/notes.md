# Advent of Code 2026 - Day 2: Fulminating Farmland

You meet some Elves tinkering wiht an interesting-looking **robot**. The robot's job is to follow a long series of colorful **waypoints**, automatically watering, fertilizing, and weeding as it travels. The Elves are trying to figure out **how far** the robot's current program will take it.

The waypoints appear in a repeating pattern of size colors **red** (r), **orange** (o), **yellow** (y), **green** (g), **blue** (b), and **violet**(v). The robot starts at a red waypoint. So, the first few waypoints look like this:

`roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...`

The robot has a **program** (your puzzle input) which tells it which color of waypoint to go to next. The robot always goes to the very next waypoint of the indicated color. So, if the robot were at a **red** waypoint, an instruction of`o` would cause it to travel a distance of `1` (to the waypoint directly in front of it), while an instruction of `r` would cause it to travel a distance of `6` before it founc the next **red** waypoint.

For example, using ^ to mark the robot's current position, suppose the robot had a program of obbvb:

```text
roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
^ initial robot position

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ robot travels distance 1 to next orange waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
    ^ robot travels distance 3 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
          ^ robot travels distance 6 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 1 to next violet waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                ^ robot travels distance 5 to next blue waypoint
```

Here are a few more examples:

A robot with program roygbv would travel a total distance of 11.
A robot with program vbgyor would travel a total distance of 30.
A robot with program vvvvvv would travel a total distance of 35.

However, the robot's actual program is much longer. 

## Part 1 - Distance Robot Travels

Starting at a red waypoint, what distance would the program cause the robot to travel?

Solution code: [part01/main.c](./part01/main.c)


### General Problem Solving Approach

- Set total to 0
- Set start to red
- do 
-   Read destination character input 
-   Calculate the distance from start to destination  
-   total = total + distance 
- while not end of file
- display total 


### C Programming Decisions

#### Reading File Data

- Create three test files: test1.txt, test2.txt and test3.txt and copy/paste the given examples from the problem statement to the test files. 

- Create a file named input.txt and copy/paste the given input data from Advent of Code's **get your puzzle input** link. (Note: you must be logged into AOC.)

- Pass file name to program when running executable. e.g. `./a.out test.txt` 

- Use fread to read waypoint character data from the file and store it in a buffer. Why fread? Faster than reading characters one at a time.

- Iterate through the buffer to process the waypoints.


#### Distance Calculation 

I created a 2D matrix to help me manually calculate the distances between waypoints.

```c
* Original part 1 solution used this lookup table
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

I wrote and tested a solution using the above matrix as a lookup table for distance calculations. While this provided the correct solution, I also thought that distance between waypoints could be calculated using a modulus operation, due to the nature of the repetitive pattern. 

An enumeration is used to define the integer values for each color and the macro provides the total valid color count.

```c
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
```

Next, I experimented with some calculations to understand the pattern and derive the following equation:  ((destination - current) + offset) % color count + 1.

where:
    - destination is next color waypoint
    - current is the current color waypoint 
    - offset is color count - 1
    - color count is the total number of valid colors 
    - 1 is added to prevent off by 1 errors

These calculations are also listed as comments in my code as a reminder of how I derived the expression.

```c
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
```

Why is the offset 5 (color count - 1) instead of 6 (color count)? Wouldn't that get rid of the need to add 1 (off by 1 condition)?

In other words, why not use the equation: ((destination - current) + color count) % count?

Look at the case when destination and current are the same color:

((destination - current) + 6) % 6 = (0 + 6) % 6 = 0 gives a distance of zero when we want a distance of 6. 

An offset of 6 (color count) requires a conditional check: if distance equals 0 set distance to 6. 

Now the code looks like this:

```c
distance = ((destination - current) + color_count) % color_count;
if (distance == 0) distance = 6; 
```

This introduces a branching statement which is less efficient than the equation:

```c 
distance = ((destination - current) + (color_count - 1)) % color_count + 1
```

Thus, my reason for using the harder to read formula.



## Part 2 - Rearrange the Colors

"Unfortunately, you've confirmed the Elves' suspicions: this program simply won't take the robot far enough.

The Elves would just give the robot a longer program, but some of the keys on their keyboard are broken, so they can't type the letters they need. The only thing they can do is rearrange the colors in the existing program.

However, they do know a trick for making the robot travel long distances. Whenever the robot is about to move, it should always get the instruction that would cause it to move the furthest. So, if the robot is at an orange waypoint, it would be best if the robot's next instruction were o (for distance 6); if there aren't any o instructions left, the next-best instruction would be r (for distance 5), and so on.

So, your job is to rearrange the colors in the robot's program so that each color causes the robot to move as far as possible. For example, suppose the robot had an initial program of rybryb:

- The robot starts at a red waypoint.
- The first instruction in the rearranged program could be r (distance 6), y (distance 2), or b (distance 4), so the first instruction should be r.
- The next instruction could again be r (distance 6), y (distance 2), or b (distance 4), so the next instruction should be r.
- Next, there are no more r instructions left to use; the options are y (distance 2) or b (distance 4). So, the next instruction should be b.
- Now, the options are b (distance 6) or y (distance 4), so the next instruction should again be b.
- Finally, the only instructions left are all y, so the last two instructions will both be y (distance 4, then distance 6).

So, the program rybryb could be rearranged into rrbbyy, giving a total distance of 32.

Here are a few more examples:

- The program vrvbvg could be rearranged into rvvvbg, a total distance of 33.
- The program groovyyoyo could be rearranged for a total distance of 55.
- The program roygbvroygbvroygbv could be rearranged for a total distance of 103.

Use the Elves' trick to rearrange the instructions in the program. Starting at a red waypoint, **what distance would the rearranged program cause the robot to travel?**"


### Part Two Algorithm 

Perform a frequency count of all waypoints. 

- Create array frequency[COLOR_COUNT] and initialize all elements to zero 
- Let wayPointCount = 0 
- Create input character buffer: inBuffer[BUFFER_SIZE]
- Let bytes_read = 0 
- read waypoint data from file into inBuffer
- while bytes_read > 0:
    - for i = 0 to bytes_read-1:
        - destination = inBuffer[i]
        - increment wayPointCount 
        - increment frequency[destination]
    - read waypoint data from fril into inBuffer 

- Let current = RED 
- Let total = 0
- while waypointCount > 0:
    - for step = 6 to step >= 1:
        - next = (current + step) % COLOR_COUNT
        - if frequency[next] > 0:
            // take the single step to next 
            total = total + step
            decrement frequency[next]
            decrement waypointCount 
            current = next 

            // use all cycles of current to current to maximize distance
            total = total + frequency[current] * COLOR_COUNT
            waypointCount = waypointCount - frequency[current]
            frequency[current] = 0
            break 

- display total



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
