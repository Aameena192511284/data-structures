import subprocess, docx
from docx.shared import Pt, Inches, RGBColor
from docx.oxml.ns import qn
from docx.oxml import OxmlElement
md=[]
def rd(p): return open(p).read().rstrip('\n')
def T(s): md.append(s.strip('\n')+'\n')
def code(p,lang='c'): md.append(f"**{p.split('/')[-1]}**\n\n~~~~{lang}\n{rd(p)}\n~~~~\n")
def out(p,cap='Output'): md.append(f"*{cap}:*\n\n~~~~\n{rd(p)}\n~~~~\n")
def block(s): md.append("~~~~\n"+s.strip('\n')+"\n~~~~\n")
def tab(p): md.append(rd(p).replace('*=','\\*=')+'\n')
def head(h,rows): T('|'+'|'.join(h)+'|\n|'+'---|'*len(h)+'\n'+'\n'.join('|'+'|'.join(r)+'|' for r in rows))
def q(n,title):
    md.append('```{=openxml}\n<w:p><w:r><w:br w:type="page"/></w:r></w:p>\n```\n')
    T(f"# Question {n}: {title}")
def part(s): T("## "+s)
def task(s): T("### "+s)

T("""
**Saveetha School of Engineering, SIMATS**

**Department of Computer Science and Engineering**

**CSA03 Data Structures – Assignment 1 (CO1)**

Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis

**Name:** Aameena I  
**Register number:** 192511284

**GitHub repository:** ______________________________

**Build and test environment:** gcc 13.3.0, Ubuntu 24.04.5 LTS, flags `-std=c99 -O2 -Wall -Wextra` (`-O0` or sanitizer flags where stated). Timings use `clock()`; they vary from machine to machine.
""")

# Q1
q(1,"Data, Data Objects and Data Structures: Hostel Mess Billing")
part("Implementation (Tasks 1–4)"); code('q1/mess.c')
task("Input file mess.txt (lines 5 and 10 are deliberately malformed)"); out('q1/mess.txt','mess.txt')
task("Tasks 1–3: records, rejected lines and bills"); out('q1/out/list.txt')
task("Task 4: sizes and offsets"); out('q1/out/sizes.txt')
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Definitions")
head(['Term','Definition','Mess example'],[
['Data','Raw facts without context','101, Arun, L, 1, 60.00'],
['Data item','A single unit of data','qty = 1'],
['Data object','A set of values of one kind','All valid meal types {B, L, D}; the set of student IDs'],
['Data structure','Organisation of data together with the operations on it','Array of MealRecord with insert, search, delete'],
['Information','Processed data that supports a decision','Arun has the highest bill, Rs. 250']])
task("Task 6: Memory layout of MealRecord (48 bytes)")
block("""
offset: 0       4                             34    35    36      40           48
        +-------+-----------------------------+-----+-----+-------+------------+
        |  id   |          name[30]           |meal | pad |  qty  |    rate    |
        | 4 B   |            30 B             | 1 B | 1 B |  4 B  |    8 B     |
        +-------+-----------------------------+-----+-----+-------+------------+
""")
T("`qty` must start at a multiple of 4, so one padding byte follows `meal`. `rate` starts at 40, already a multiple of 8. There is no tail padding because 48 is a multiple of 8.")
task("Task 7: Array of structures against parallel arrays")
head(['Aspect','Array of structures','Parallel arrays'],[
['Access pattern','All fields of one record are adjacent; good for printing or moving a whole record','Each field is contiguous; good when a scan needs only id, qty and rate'],
['Memory per record','48 B (includes name, meal and 1 B padding)','16 B for id, qty, rate only; names and meals would need two more arrays (31 B)'],
['Code clarity','One variable per record; insert and delete move one object','Several arrays must be kept in step; easy to introduce index errors']])
task("Task 8: Why a data structure is organisation plus operations")
T("The array of `MealRecord` fixes the **organisation**: records are contiguous and record *i* is at base + i × 48. That alone does not say how it behaves. The **operations** complete the definition: `insert_rec` appends at the end and doubles the capacity when full (amortised O(1)); `search_rec` scans by id (O(n)); `delete_rec` shifts later records left to keep the array gap-free (O(n)). The same memory used with push and pop only would be a stack, and kept sorted by id it would allow O(log n) search but O(n) insertion. The demonstration below runs all three operations.")
out('q1/out/demo.txt')
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Records and bytes (name and meal are not copied into the parallel layout)")
T("|Records read|Lines rejected|Array of structures (bytes)|Parallel arrays (bytes)|\n|---|---|---|---|\n"+rd('q1/out/stats.txt'))
task("Task 10: Boundary tests")
T("Inputs: empty file; a line without the rate; quantity 0; rate −60; a name of 40 characters. Quantity 0 is accepted as a zero-value entry; a negative rate is rejected.")
out('q1/out/tests.txt')
task("Task 11: Time per bill computation (10 runs × 200 repetitions)")
T("|Records|Array of structures (ms)|Parallel arrays (ms)|\n|---|---|---|\n"+rd('q1/out/time.txt'))
T("At 1,000 and 10,000 records the data fits in cache and the two layouts are close. At 100,000 records the structure array (4.8 MB) is about twice as slow as the parallel arrays (1.6 MB), because every 48-byte record loaded carries bytes the bill never uses.")
task("Task 12: Member order"); code('q1/reorder.c'); tab('q1/out/reorder.txt')
T("The least padding (1 byte, size 48) comes from *id, name, meal, qty, rate* and *rate, id, qty, name, meal*. The members total 47 bytes and the alignment is 8, so 48 is the smallest possible size.")

# Q2
q(2,"Abstract Data Types: Hospital OPD Token Queue")
part("Implementation (Tasks 1–4)")
task("Task 1: ADT specification"); out('q2/queue_spec.txt','queue_spec.txt')
code('q2/queue.h'); task("Task 2: Circular array"); code('q2/queue_array.c')
task("Task 3: Linked list"); code('q2/queue_list.c')
task("Task 4: Driver and switch"); code('q2/queue.c'); code('q2/driver.c')
T("Compile with `gcc driver.c queue.c` for the array version and add `-DUSE_LIST` for the linked list.")
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Axioms")
head(['#','Axiom','Array','List'],[
['A1','IsEmpty(Create()) = true','holds','holds'],['A2','IsEmpty(Enqueue(q, x)) = false','holds','holds'],
['A3','Front(Enqueue(Create(), x)) = x','holds','holds'],['A4','Dequeue(Enqueue(Create(), x)) leaves an empty queue','holds','holds']])
out('q2/out/axioms_array.txt','Array version (the list version prints the same)')
task("Task 6: Trace of the circular queue, capacity 5 (start: front 0, rear 4, size 0)"); out('q2/out/array.txt')
task("Task 7: Comparison")
head(['Aspect','Circular array','Linked list'],[
['Capacity limit','Fixed at compile time (N)','Heap memory; limited to N here to honour the specification'],
['Memory per element','4 B','16 B node (plus allocator overhead)'],
['Time per operation','O(1), no allocation','O(1), one malloc or free'],
['Failure mode','Full queue: returns 0','Full (N) or malloc failure: returns 0']])
task("Task 8: Abstraction and information hiding")
T("Only the implementation file selected at compile time changed. The driver source, the header, the function names and the return values stayed the same. The driver sees an incomplete type `Queue`, so it cannot depend on arrays or nodes. This is abstraction (using *what* the queue does) supported by information hiding (keeping *how* private).")
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Both outputs side by side"); out('q2/out/side.txt')
task("Task 10: Empty, full, wrap-around, capacities 1 and 2")
out('q2/out/edge_array.txt','Capacity 5: dequeue on empty, enqueue on full, wrap-around')
out('q2/out/cap1_array.txt','Capacity 1'); out('q2/out/cap2_array.txt','Capacity 2')
out('q2/out/same.txt','diff of array and list outputs')
task("Task 11: Enqueue–dequeue pairs, mean of 5 runs")
out('q2/out/time_array.txt','Array'); out('q2/out/time_list.txt','Linked list')
T("The list is about 3.7 times slower because each pair calls `malloc` and `free`. Both scale linearly with the number of pairs.")
task("Task 12: Bytes for 1,000 waiting tokens")
out('q2/out/bytes_array.txt','Array (N = 1000)'); out('q2/out/bytes_list.txt','Linked list')
head(['Implementation','Calculation','Bytes'],[
['Array','1000 × 4 + front, rear, size (3 × 4)','4,012'],
['Linked list','header 32 + 1000 × node 16 (4 data, 4 padding, 8 pointer)','16,032']])

# Q3
q(3,"Realization of an ADT in C: Text Editor Undo History")
part("Implementation (Tasks 1–4)"); code('q3/stack.h'); code('q3/stack.c'); code('q3/main.c'); code('q3/bad.c')
out('q3/out/bad.txt','Compiler error for bad.c'); code('q3/Makefile','makefile')
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Header, source and opaque type")
T("The header `stack.h` is the public contract (types and prototypes); `stack.c` holds the definitions. Include guards stop the header being processed twice in one translation unit. `typedef struct Stack Stack;` declares the name without the members, so client code can hold a pointer but cannot read `s->top`.")
block("""
  +----------+   #include    +-----------+   #include    +-----------+
  |  main.c  | ------------> |  stack.h  | <------------ |  stack.c  |
  +----------+               +-----------+               +-----------+
       | compile                                               | compile
       v                                                       v
    main.o  ------------------------ link ------------------ stack.o  ---> editor
""")
task("Task 6: One growth step (capacity 4 to 8)")
block("""
BEFORE                                   AFTER st_push(s, e)
s --> [data | top=4 | capacity=4]        s --> [data | top=5 | capacity=8]
        |                                        |
        v                                        v
      [a|b|c|d]                                [a|b|c|d|e|_|_|_]
""")
T("`st_create` allocates the struct and the data array. `st_push` calls `realloc`, which may extend the block or move it and free the old one. `st_destroy` frees the data array first and then the struct. The caller only has to call `st_destroy`.")
task("Task 7: Amortised analysis")
T("With doubling from capacity 4, copies happen at sizes 4, 8, 16, …, 2^k < n. Their sum is 4 + 8 + … + 2^k < 2 × 2^k < 2n, so n pushes cost fewer than 2n copies: **O(n)** in total, **O(1) amortised** per push.\n\nWith growth by +10, a copy happens every 10 pushes at sizes 4, 14, 24, …, giving about n/10 copies of average size n/2, a total of about n²/20: **O(n²)** in total, O(n) amortised per push.")
task("Task 8: Error handling")
head(['Method','Behaviour','Suitable for'],[
['Return code','Caller decides what to do','Expected conditions such as an empty stack'],
['assert()','Aborts; disabled by NDEBUG','Programmer errors and invariants'],
['exit()','Ends the whole program','Unrecoverable failure in an application, not in a library']])
T("`st_pop` uses a return code. Undo on an empty history is a normal user action, so the editor must not be terminated.")
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Replay of 10,000 edits with random undos"); out('q3/out/replay.txt')
task("Task 10: AddressSanitizer / LeakSanitizer")
out('q3/out/asan_clean.txt','With st_destroy (no report, clean exit)'); out('q3/out/asan_leak.txt','Built with -DNO_DESTROY')
task("Task 11: Doubling against +10, 100,000 pushes"); code('q3/growth.c'); tab('q3/out/growth.txt')
T("*Elements copied* is the logical worst case, counted as if every `realloc` moved the block. The measured time gap (about 4×) is far smaller than the copy count suggests because the C library can often extend a block or remap its pages without copying. The analysis still gives the guaranteed bound.")
task("Task 12: Linked-list storage, same stack.h and main.c"); code('q3/stack_list.c')
out('q3/out/replay_list.txt'); out('q3/out/diff.txt','diff replay.txt replay_list.txt')

# Q4
q(4,"Primitive and Non-primitive, Linear and Non-linear Structures: Smart Campus Data")
part("Implementation (Tasks 1–4)"); out('q4/campus.txt','campus.txt'); code('q4/campus.c')
task("Task 1: Type sizes and ranges"); tab('q4/out/limits.txt'); out('q4/out/wrap.txt','Wrap-around demonstration')
task("Tasks 2–3: Traversals, neighbours and children"); out('q4/out/structures.txt')
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Classification")
block("""
Data types
|-- Primitive:      int, char, float, double, pointer
|-- Non-primitive:  data structures
    |-- Linear:      array, linked list, stack, queue
    |-- Non-linear:  tree, graph
ADTs (List, Stack, Queue, Tree, Graph) are the logical specifications;
arrays and linked nodes are the ways of implementing them.
""")
task("Task 6: Linear against non-linear")
head(['Aspect','Linear','Non-linear'],[
['Relation between elements','One predecessor and one successor','One-to-many or many-to-many'],
['Levels','Single level','Hierarchy or network'],
['Traversal','One pass in sequence','DFS, BFS, preorder and others'],
['Implementation','Usually simple','Needs links, matrices or parent arrays'],
['Typical use','Queues, undo, lists','Maps, organisation charts, file systems']])
task("Task 7: Static (array) against dynamic (linked) storage")
head(['Aspect','Array','Linked list'],[
['Size flexibility','Fixed unless reallocated','Grows and shrinks node by node'],
['Access by position','O(1)','O(n)'],['Insertion','O(n) shifts','O(1) after O(n) traversal'],
['Memory overhead','None per element; unused slots possible','One pointer per element plus allocator overhead']])
task("Task 8: Choice of structure")
head(['Need','Structure','Reason'],[
['Undo history','Stack','The latest action is reversed first'],
['Bus-route map','Graph (adjacency list)','Stops have many connections and the map is sparse'],
['Class hierarchy','Tree','Parent–child relationship'],
['Roll-number lookup','Hash table (or sorted array)','Average O(1) (or O(log n)) search by key'],
['Token system','Queue','First come, first served']])
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Explanation of the outputs"); out('q4/out/wrap.txt')
T("Unsigned arithmetic is modulo 2^N, so 255 + 1 and UINT_MAX + 1 both give 0. In `double`, 0.1, 0.2 and 0.3 are inexact binary fractions and the rounded sum differs from the nearest value to 0.3, so the test is false. In `float` the rounding errors happen to produce the same value as `0.3f`, so it is true. Compare floating-point values with a tolerance.")
task("Task 10: Shifts and hops"); tab('q4/out/shifts.txt')
task("Task 11: Traversal time, mean of 10 runs"); tab('q4/out/time.txt')
T("Both are O(n), but the array is about 6–7 times faster. Its elements are contiguous and the address of the next one is known in advance, which suits cache prefetching. A list must read each node before it knows where the next is, and each node is larger.")
task("Task 12: Graph memory, V = 100, E = 300"); tab('q4/out/graph.txt')
T("Assumptions: `sizeof(int)` = 4, pointer = 8, list node = 16 (int, padding, pointer). Matrix: 100 × 100 × 4 = 40,000. List: 100 × 8 + 600 × 16 = 10,400. Allocator bookkeeping is not counted.")

# Q5
q(5,"Arrays: Cinema Seat Booking and a Sparse Fault Grid")
part("Implementation (Tasks 1–4)"); code('q5/cinema.c')
for f in ['waiting.txt','seats.txt','grid.txt']: out('q5/'+f,f)
out('q5/out/basic.txt','Output of Tasks 1, 2 and 4 (Task 3 is verified under Task 9)')
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Address formulas")
T("Let B be the base address and w the element size.\n\n- 1-D, A[L..U]: Loc(A[i]) = B + (i − L)·w.\n- 2-D, A[L1..U1][L2..U2], with m = U1 − L1 + 1 rows and n = U2 − L2 + 1 columns:\n    - Row-major: (i − L1) full rows come first, so Loc = B + [(i − L1)·n + (j − L2)]·w.\n    - Column-major: (j − L2) full columns come first, so Loc = B + [(j − L2)·m + (i − L1)]·w.\n\nThe two orders differ when (i − L1)(n − 1) ≠ (j − L2)(m − 1). They always agree for the first and last elements, and for every element if the array has a single row or column.")
task("Task 6: Numerical problems")
T("**(a)** A[−5..10][3..20], B = 1000, w = 4: m = 16, n = 18.\n\n- Row-major: 1000 + [(2+5)×18 + (7−3)]×4 = 1000 + 130×4 = **1520**\n- Column-major: 1000 + [(7−3)×16 + (2+5)]×4 = 1000 + 71×4 = **1284**\n\n**(b)** A[0..3][0..4][0..5], row-major, B = 500, w = 2: dimensions 4, 5, 6.\n\nLoc(A[2][3][4]) = 500 + [2×5×6 + 3×6 + 4]×2 = 500 + 82×2 = **664**")
task("Task 7: Shifts for insertion and deletion")
head(['Operation','Best','Average','Worst'],[
['Insert at index i (n − i shifts)','0 (end)','n/2 (positions 0..n equally likely)','n (front)'],
['Delete at index i (n − 1 − i shifts)','0 (end)','(n − 1)/2','n − 1 (front)']])
T("Average insertion: (1/(n+1)) Σ(n − i) for i = 0..n = n/2. Average deletion: (1/n) Σ(n − 1 − i) for i = 0..n−1 = (n − 1)/2.")
task("Task 8: When triplet form saves memory")
T("With integers of size s, the full matrix needs m·n·s bytes and the triplet form 3(t + 1)·s bytes (one header row). Triplet is smaller when 3(t + 1) < m·n, that is **t < mn/3 − 1**. For 100 × 100: t < 3332.33, so triplet saves memory up to t = 3332 (about 33.3% non-zeros).")
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Computed against actual offsets, 6 × 8 array (bytes)"); tab('q5/out/address.txt')
task("Task 10: Shift counts"); tab('q5/out/shifts.txt')
task("Task 11: Row order against column order, 4096 × 4096"); tab('q5/out/order.txt')
T("C stores arrays in row-major order. Row traversal reads neighbouring addresses and uses every integer of each cache line. Column traversal jumps 16 KB at each step, causing many cache and TLB misses, and is about 7–8 times slower.")
task("Task 12: Full against triplet form, 100 × 100"); tab('q5/out/sparse.txt')
T("Memory break-even is about 33.3% non-zeros. Triplet transpose is O(n + t) and full transpose is O(m·n), so triplet time rises with density; the time break-even was near 30%.")

# Q6
q(6,"Recursion: Backup Scheduling and Archive Checks")
part("Implementation (Tasks 1–4)"); code('q6/rec.c'); out('q6/out/demo.txt'); out('q6/out/hanoi4.txt','Tower of Hanoi, n = 4')
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Call stack of fact(4) and recursion tree of fib(5)")
block("""
BUILD-UP (stack grows)                 UNWINDING (frames return)
fact(4)  recursive, waits for 4*?      fact(1) returns 1     (base)
  fact(3)  recursive, waits 3*?        fact(2) returns 2*1 = 2
    fact(2)  recursive, waits 2*?      fact(3) returns 3*2 = 6
      fact(1)  BASE CASE               fact(4) returns 4*6 = 24
Calls = 4, maximum depth = 4
""")
block("""
                      f(5)
              /                  \\
           f(4)                  f(3)
         /       \\              /     \\
      f(3)       f(2)        f(2)    f(1)*
     /    \\      /   \\       /   \\
   f(2)  f(1)*  f(1)* f(0)* f(1)* f(0)*
   /  \\
 f(1)* f(0)*
* = base case. Total calls = 15 (7 recursive, 8 base).
""")
task("Task 6: Recurrences")
T("- **Factorial:** T(n) = T(n−1) + c = T(n−2) + 2c = … = T(1) + (n−1)c, so **O(n)**.\n- **Hanoi:** T(n) = 2T(n−1) + 1 with T(1) = 1. Expanding: 2^(n−1)·T(1) + 2^(n−2) + … + 1 = **2^n − 1**, so O(2^n).\n- **Binary search:** T(n) = T(n/2) + c = T(n/2^k) + kc. With n/2^k = 1, k = log₂n, so **O(log n)**.")
task("Task 7: Stack space (frame sizes from gcc -O0 -fstack-usage)")
head(['Function','Maximum depth','Frame (B)','Space'],[
['fact','n','48','O(n)'],['gcd(a, b)','O(log min(a, b))','32','O(log n)'],['power','log₂n + 2','48','O(log n)'],
['bsearch_rec','log₂n + 2','64','O(log n)'],['fib_plain / fib_memo','n','48','O(n) (memo table also O(n))'],
['fib_iter, fact_loop','1','16','O(1)'],['hanoi','n + 1','32','O(n)'],['fact_tail, sum_tail at -O0','n','32','O(n)'],['sum_rec','n + 1','32','O(n)']])
task("Task 8: Recursion against iteration")
head(['Aspect','Recursion','Iteration'],[
['Time','Extra call overhead; may repeat work','Usually faster'],['Space','One frame per level','Usually O(1)'],
['Clarity','Natural for Hanoi, trees, divide and conquer','Simple for linear loops'],['Risk','Stack overflow','Loop-condition errors']])
T("**Tail-call optimisation** reuses the current frame when the recursive call is the last action, turning the recursion into a jump. The C standard does not require it: it depends on the compiler, the optimisation level and the code, so correct programs must not rely on it.")
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Fibonacci calls and time per computation"); tab('q6/out/fib.txt')
T("Theory: plain calls = 2F(n+1) − 1 (177 for n = 10, 29,860,703 for n = 35), about O(1.618^n); memoized calls = 2n − 1; iterative steps = n. The measured counts match exactly. Sub-microsecond times are dominated by measurement overhead.")
task("Task 10: Tower of Hanoi"); tab('q6/out/hanoitab.txt')
task("Task 11: Depth before failure (stack limit 8 MB)"); tab('q6/out/depth.txt')
T("At -O0 each level keeps a frame, so both versions overflow between 100,000 and 500,000 levels (8 MB / 32 B ≈ 262,000). At -O2 gcc turned the tail call into a loop, so the depth no longer grows.")
task("Task 12: Boundary tests"); out('q6/out/tests.txt')
T("`fact(21)` exceeds the 64-bit unsigned range, so the function returns 0 as an overflow signal. gcd(0, 0) returns 0 by convention. A negative exponent returns the reciprocal.")

# Q7
q(7,"Performance Analysis and Measurement: Exam Result Lookup")
part("Implementation (Tasks 1–4)"); code('q7/perf.c'); code('q7/plot.py','python')
task("Task 2: Frequency counters"); tab('q7/out/frags.txt')
T("The timing harness (`search_ns`) repeats until 0.1 s has passed. `fill` generates sorted, reverse-sorted and random inputs.")
part("Design and Analysis (Tasks 5–8)")
task("Task 5: Frequency counts (body executions)")
head(['Fragment','T(n)','Order'],[['(a) single loop','n','Θ(n)'],['(b) nested n × n','n²','Θ(n²)'],
['(c) i *= 2 (escaped)','⌈log₂n⌉','Θ(log n)'],['(d) inner loop to i','n(n+1)/2','Θ(n²)']])
md[-1]=md[-1].replace('i *= 2 (escaped)','i \\*= 2')
task("Task 6: Asymptotic notation")
T("- f(n) = O(g(n)) if there are c > 0 and n0 such that 0 ≤ f(n) ≤ c·g(n) for all n ≥ n0.\n- f(n) = Ω(g(n)) if 0 ≤ c·g(n) ≤ f(n) for all n ≥ n0.\n- f(n) = Θ(g(n)) if c1·g(n) ≤ f(n) ≤ c2·g(n) for all n ≥ n0, with c1, c2 > 0.\n\n**Proof.** For n ≥ 1: 3n² ≤ 3n² + 5n + 2, and 3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = 10n². So with **c1 = 3, c2 = 10, n0 = 1**, 3n² + 5n + 2 = Θ(n²).")
task("Task 7: Comparisons")
head(['Algorithm','Best (input)','Average','Worst (input)'],[
['Linear search','1 (key first)','(n+1)/2','n (key last or absent)'],
['Binary search','1 (key at middle)','about log₂n − 1','⌊log₂n⌋ + 1 (deepest or absent key)'],
['Insertion sort','n − 1 (sorted)','about n(n−1)/4 + n − H(n)','n(n−1)/2 (reverse sorted)']])
T("Selection sort makes n(n−1)/2 comparisons on every input. H(n) is the n-th harmonic number.")
task("Task 8: Space complexity")
head(['Algorithm','Input','Auxiliary','Recursion stack'],[['Linear search','O(n)','O(1)','none'],
['Binary search (loop)','O(n)','O(1)','none'],['Binary search (recursive)','O(n)','O(1) per frame','O(log n)'],
['Insertion sort','O(n)','O(1)','none'],['Selection sort','O(n)','O(1)','none']])
T("**Time–space trade-off:** a hash index of register numbers uses O(n) extra memory to give average O(1) look-up.")
tab('q7/out/space.txt')
T("Auxiliary bytes are the scalar local variables (loop indices and temporaries), calculated from `sizeof(int)`; parameters and saved registers are not included.")
part("Experimental Investigation (Tasks 9–12)")
task("Task 9: Measured against theoretical comparisons"); tab('q7/out/counts.txt')
T("Searches are on a sorted array; linear and binary averages are over all present keys, and worst binary uses an absent key. Insertion average is the mean of 5 random arrays.")
task("Task 10: Sorting time on random input, mean of 5 runs"); tab('q7/out/sortt.txt')
T("![Time against n](q7/out/plot.png){width=6in}")
T("Both curves are quadratic. Insertion sort is faster because on average it does about half as many comparisons as selection sort.")
task("Task 11: Doubling ratios"); tab('q7/out/ratio.txt')
T("Linear search is close to 2, binary search close to 1 (one extra probe per doubling) and insertion sort close to 4. Small deviations come from cache effects, timer resolution and system noise.")
task("Task 12: 50,000 records, 20,000 look-ups"); tab('q7/out/compare.txt')
T("**Recommendation: sort once with `qsort`, then use binary search.** It took about 7 ms in total, against about 311 ms for repeated linear search and 383 ms for insertion sort plus binary search. Insertion sort's O(n²) preparation cancels the benefit of fast searching at this size.")

md_text='\n'.join(md)
open('report.md','w').write(md_text)
subprocess.run(['pandoc','report.md','-f','markdown-implicit_figures','-o','report.docx','--highlight-style=monochrome'],check=True)

d=docx.Document('report.docx')
for s in d.sections:
    s.page_width,s.page_height=Inches(8.27),Inches(11.69)
    s.left_margin=s.right_margin=s.top_margin=s.bottom_margin=Inches(0.75)
    p=s.footer.paragraphs[0]; p.alignment=1
    f=OxmlElement('w:fldSimple'); f.set(qn('w:instr'),'PAGE'); p._p.append(f)
names=[x.name for x in d.styles]
def font(n,size,name='Calibri',color=None,bold=None):
    if n not in names: return
    st=d.styles[n]; st.font.name=name; st.font.size=Pt(size)
    rf=st.element.get_or_add_rPr().get_or_add_rFonts()
    for a in ('w:ascii','w:hAnsi','w:cs'): rf.set(qn(a),name)
    for a in ('w:asciiTheme','w:hAnsiTheme','w:cstheme','w:eastAsiaTheme'): rf.attrib.pop(qn(a),None)
    if color: st.font.color.rgb=RGBColor.from_string(color)
    if bold is not None: st.font.bold=bold
for n in ['Normal','Body Text','First Paragraph','Compact']: font(n,11)
font('Heading 1',15,color='1F3864',bold=True); font('Heading 2',13,color='1F3864',bold=True); font('Heading 3',11.5,color='1F3864',bold=True)
font('Source Code',8,'Consolas'); font('Verbatim Char',8.5,'Consolas')
for t in d.tables:
    pr=t._tbl.tblPr; b=OxmlElement('w:tblBorders')
    for e in ('top','left','bottom','right','insideH','insideV'):
        x=OxmlElement('w:'+e); x.set(qn('w:val'),'single'); x.set(qn('w:sz'),'4'); x.set(qn('w:color'),'808080'); b.append(x)
    pr.append(b)
    for c in t.rows[0].cells:
        sh=OxmlElement('w:shd'); sh.set(qn('w:val'),'clear'); sh.set(qn('w:fill'),'D9E2F3'); c._tc.get_or_add_tcPr().append(sh)
        for p in c.paragraphs:
            for r in p.runs: r.bold=True
    for row in t.rows:
        for c in row.cells:
            for p in c.paragraphs:
                for r in p.runs: r.font.size=Pt(9.5)
d.save('/mnt/user-data/outputs/CSA03_Assignment1_192511284.docx')
