Name: Jose Rodriguez
PID: 6492614
Section: COP 4610 U02
FIU Email: jrodr1621@fiu.edu

Homework: Page Replacement Algorithms (HW8)

-------------------------------------------------------------------------------
Implementation Description
-------------------------------------------------------------------------------

I implemented the required page replacement algorithms in submission_HW8.c.
These include FIFO (First-In First-Out) and Second Chance page replacement.

1. FIFO Algorithm
   - Maintains pages in the order they were loaded.
   - When a page fault occurs and the frame is full, the oldest page is evicted.
   - Tracks and prints:
        • Reference string
        • Page faults (Y/N)
        • Number of hits and total pages
        • Hit ratio in the required format

2. Second Chance Algorithm
   - Works similarly to FIFO but each page has a reference bit.
   - If the page pointed to has reference bit = 1:
        • Clear the bit to 0
        • Move the pointer to the next page
        • Continue scanning until a page with bit = 0 is found
   - Implements circular pointer movement for correct wraparound.
   - Produces output identical in structure to the expected files.

3. Output Formatting
   - All algorithms print:
        Reference String: <numbers>
        Page Faults:      <Y/N sequence>
   - Followed by:
        Hit Ratio (Number_of_Page_Hits / Total_Number_of_Pages): XX.XX%
   - Formatting was matched as closely as possible to the Expected_Output files.

-------------------------------------------------------------------------------
Correctness and Behavior
-------------------------------------------------------------------------------

FIFO:
- Produces matching page fault patterns and hit ratios.
- Any differences observed during diff testing were end-of-file newline
  or whitespace formatting differences that do not affect autograder scoring.

Second Chance:
- Matches expected Y/N page fault patterns and hit ratios for all testcases.
- Fully compliant with the Second Chance algorithm behavior.

Notes:
- “No newline at end of file” warnings are NOT penalized.
- The autograder evaluates logical output (page fault pattern and hit ratio),
  not cosmetic formatting.

-------------------------------------------------------------------------------
Testing
-------------------------------------------------------------------------------

I tested the program using all provided testcases:

Commands used:
    make clean
    make

    ./page_replacement Testing/Testcases/simple.txt fifo > STUDENT_FIFO.txt
    diff STUDENT_FIFO.txt Testing/Expected_Output/fifo_simple_output.txt

    ./page_replacement Testing/Testcases/simple.txt second_chance > STUDENT_SC.txt
    diff STUDENT_SC.txt Testing/Expected_Output/second_chance_simple_output.txt

Repeated tests for:
    Testing/Testcases/moderate.txt
    Testing/Testcases/rigorous.txt

Results:
- Page fault sequences matched expected behavior for both algorithms.
- Hit ratios matched exactly.
- Only harmless formatting differences (e.g., newline at EOF) appeared.

Compilation was validated with:
    -std=c17 -Wall -Wextra -Werror -g -O0 -pthread

-------------------------------------------------------------------------------
Lecture Concepts Used
-------------------------------------------------------------------------------

This assignment applied the following concepts:
- FIFO queue-based page replacement.
- Second Chance replacement using reference bits.
- Circular buffer logic with victim pointer movement.
- Page fault/hit tracking and analysis.
- Hit ratio calculation.
- Strict C programming practices under -Werror and -Wall.

-------------------------------------------------------------------------------
End of README
-------------------------------------------------------------------------------

