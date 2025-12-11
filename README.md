*This project has been created as part of the 42 curriculum by abouzkra*

# Description
> **push_swap** is a project that introduces us to algorithmic problem solving and complexity otimizations.
The project consists of creating two programs:
- **push_swap**: takes a sequence of random numbers, and using the stacks a and b it sorts them in the least number of operations and outputs them to the terminal.
- **checker** (bonus): reads operations from standard input and checks whether they correctly sort the stack.

### What is complexity

> In computer science we need a way to evaluate the efficiency of our algorithms, this is where we've introduced the concept of **Complexity**.

- **Time complexity:** represents the amount of time an algorithm takes to complete based on the number of elements it processes.
  - Expressed in Big O notation: `O(n)`, `O(n^2)`, `O(nlog(n))` ...
  - Examples from my push_swap:
    - Sorting 3 numbers is done in constant time: `O(n)`
    - Sorting numbers in an array to find the median: `O(n ^ 2)`
    - Stack operations (`sa`, `sb`, `ss`, `pa`, `pb` ...): `O(n)`
    - ...
- **Space complexity:** represents the amount of memory an algorithm uses in relation to the input size.
  - Includes memory of data structurs, variables, recursion stack ...
  - Examples in my push_swap:
    - Storing the CDLL: `O(n)`
    - Storing the stack: `O(1)`

- **Time complexity of common sorting algorithms**:
 
| Sorting Algorithm      | Best Case      | Average Case   | Worst Case     | Notes                                   |
|------------------------|---------------|---------------|---------------|----------------------------------------|
| Bubble Sort            | `O(n)`          | `O(n²)`         | `O(n²)`         | Simple, stable, inefficient for large n |
| Insertion Sort         | `O(n)`          | `O(n²)`         | `O(n²)`         | Efficient for small or nearly sorted data |
| Merge Sort             | `O(n log n)`    | `O(n log n)`    | `O(n log n)`    | Stable, uses extra memory                |
| Quick Sort             | `O(n log n)`    | `O(n log n)`    | `O(n²)`         | Fast in practice, not stable             |
| Counting Sort          | `O(n + k)`      | `O(n + k)`      | `O(n + k)`      | k = range of input, stable               |
| Radix Sort             | `O(nk)`         | `O(nk)`         | `O(nk)`         | k = number of digits, stable             |


### What is the stack
> **Stack** is an abstract data type in CS that operates based on the LIFO (Last In First out) principle, meaning the last element added is the first one to be removed.

Let's go through my implementation of this data structure:
<br>
I've implemented it using the CDLL (Circular doubly linked list) data structure, which is just a linked list with extra infos:
- Each node has two pointers: one to the next node and the other to the previous node
- The first node's previous pointer points to the last node
- The last node's next element points to the first node
<br>

**CDLL**
```c
typedef struct s_node
{
	int				data;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;
```
<br>

**Stack**

```c
typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;
```
<br>
I've implemented the stack using CDLL for the following benefits :

- **Efficient bidirectional opertions:** we can easily traverse the stack in both directions using the `prev` and `next` pointers.
- **Constant time insertion and deletion:** Adding or removing nodes at the top or bottom of the stack takes `O(1)` time, because we only need to update pointers.
- **Simplified rotation operations:** because the list is circular, rotating/reverse rotating the stack is just a matter  of updating the top pointer.

# Quick overview of my algorithm
> I used a strategy that combines **small set optimization**, **cost-based insertion** and **combining a and b rotations** to minimize the number of moves.

### Step by Step process

1. **Split the stack**
  - The algorithm first finds the median of stack A.  
  - Elements greater than or less than the median are pushed to stack B (`pb`).
  - Some elements in B may be rotated (`rb`) to balance the distribution.

2. **Sort small sets directly**
  - When stack A has only 3 elements, the sort3 function sorts them optimally using a minimal number of operations (`sa`, `ra`, `rra`).
  - Cost-based reinsertion
  - For each node in B, the algorithm calculates a cost structure that determines the minimal number of rotations needed in both stacks to insert it into the correct position in A.
  - The node with the lowest total cost is chosen for insertion.

3. **Perform optimal moves**
  - The algorithm executes rotations efficiently:
    - If both stacks need rotation in the same direction, combined operations (`rr` or `rrr`) are used.
    - Remaining moves are performed individually (`ra`, `rra`, `rb`, `rrb`).
  - The node is then pushed from B to A (`pa`).

4. **Finalize the sorted stack**
  - After all elements are moved back to A, the minimum element is rotated to the top (rotate_min_to_top) to complete the sort.
## Benchmarks

| Number of Elements | Approx. Number of Operations |
|-------------------|-----------------------------|
| 100               | 400 to 550                      |
| 500               | 4200 to 4900                   |

## Bonus explanation (Checker program)

### How it works

1. **Read operations from the standard input**
	- Each line is a stack operation
 	- The `compress_op` function encodes the operation read into an integer for optimized comparison, it returns `-1` on invalid operation.
2. **Execute operations**
   	- The `execute_op` function applies the corresponding operation to stacks `a` and `b`:
   		- it compares the encoded operation to the following predefined values, each value in this enum is an integer that corresponds to the respective operation:
	```c
	typedef enum e_op
	{
		OP_SA = 's' << 16 | 'a' << 8 | '\n',
		OP_SB = 's' << 16 | 'b' << 8 | '\n',
		OP_SS = 's' << 16 | 'b' << 8 | '\n',
		OP_PA = 'p' << 16 | 'a' << 8 | '\n',
		OP_PB = 'p' << 16 | 'b' << 8 | '\n',
		OP_RA = 'r' << 16 | 'a' << 8 | '\n',
		OP_RB = 'r' << 16 | 'b' << 8 | '\n',
		OP_RR = 'r' << 16 | 'r' << 8 | '\n',
		OP_RRA = 'r' << 24 | 'r' << 16| 'a' << 8 | '\n',
		OP_RRB = 'r' << 24 | 'r' << 16| 'b' << 8 | '\n',
		OP_RRR = 'r' << 24 | 'r' << 16| 'r' << 8 | '\n',
	}	t_op;
	```
	- If the operation is valid it gets executed, if not the program writes `Error!` to the standard error and terminates.
3. **Check the final state of stacks**
	- After all operations are applied without errors, the checker verifies:
		- Stack `a` is sorted in ascending order.
  		- Stack `b` is empty.
    - Outputs `OK` if the stack is sorted correctly. or `KO` otherwise.

# Instructions

- **Making the project (push_swap program):**

```bash
make
```

- **Making the bonus (checker program):**

```bash
make bonus
```

- **Object file cleanup:**

```bash
make clean
```

- **Full cleanup:**

```bash
make fclean
```

- **Rebuilding the project:**
```bash
# for push_swap
make re

# for checker
make re bonus
```

### Program usage
- **push_swap**:

```bash
./push_swap 3 4 -1 0 -11
```

- **checker**:
  
```bash
./push_swap 3 4 -1 0 -11 | ./checker 3 4 -1 0 -11
# Output: OK
```

# Resources
### Links

- [Algorithmic Complexity](https://devopedia.org/algorithmic-complexity)
- [Time and Space Complexity](https://www.hackerearth.com/practice/basic-programming/complexity-analysis/time-and-space-complexity/tutorial/)
- [Greedy algorithms](https://en.wikipedia.org/wiki/Greedy_algorithm)

### AI Usage

- Understanding the project and clarifying rules and requirements
- Explaining concepts such as **Complexity**, **Data structures**, **algorithm optimization** ...
- Helping with algorithm optimization ideas like cost calculation, splitting the stack ...
- Refining this documentation with grammatically correct paragraphs, and explanatory diagrams.

⚠️ No AI-generated code was used in the final submission; all code was written and implemented manually. AI assistance was limited to **conceptual guidance and explanations**.
