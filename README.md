# cis165-final-lab

I knew the writing this README would be a pain so I had Claude generate a template.

## Plan

### sort_students.cpp

Inputs/Outputs

- Input: Five practice records from student.txt. Each record has a name, ID and GPA.
- Output: sorted_student.txt contains the records in alphabetical order by name. The program prints a confirmation after writing the file.

Variables

- MAX_STUDENTS is 5, the number of slots in each array.
- NAME_WIDTH is 12, ID_WIDTH is 8 and GPA_WIDTH is 6.
- names holds strings, ids holds integers and gpas holds decimal values.
- count tracks how many complete records were read.
- currentName, currentId and currentGpa hold the record being inserted.
- position tracks the slot to the left of the current record.

Steps

1. Open student.txt with fstream. Stop with an error if it does not open.
2. Read a name, ID and GPA into matching array slots. Increase count after each complete record. Stop if fewer than five records were read.
3. Start at slot 1. Save the current record and compare its name with the names to its left. Shift larger names and their matching IDs and GPAs one slot right.
4. Put the saved values into the empty slot. Repeat until every record is sorted.
5. Open sorted_student.txt. Stop if it cannot be opened. Write the three columns with setw and show each GPA to one decimal place.
6. Close the output file and check for a write error before printing the confirmation.

## Tests

The expected records below were written down before running the tests. Each line contains a name, ID and GPA. Spacing is simplified in the test notes.

Assigned expected output

~~~
Alex 1023 3.8
Brian 1033 3.6
John 1001 3.9
Maria 1044 3.2
Zoe 1066 2.7
~~~

### 1. Assigned records

Starting data

~~~
Alex 1023 3.8
Maria 1044 3.2
John 1001 3.9
Zoe 1066 2.7
Brian 1033 3.6
~~~

Expected and actual output

~~~
Alex 1023 3.8
Brian 1033 3.6
John 1001 3.9
Maria 1044 3.2
Zoe 1066 2.7
~~~

Match? Yes

### 2. Already sorted

Starting data

~~~
Alex 1023 3.8
Brian 1033 3.6
John 1001 3.9
Maria 1044 3.2
Zoe 1066 2.7
~~~

Expected and actual output are the five records above in the same order. Match? Yes

### 3. Reverse order

Starting data

~~~
Zoe 1066 2.7
Maria 1044 3.2
John 1001 3.9
Brian 1033 3.6
Alex 1023 3.8
~~~

Expected and actual output are the same five alphabetical records shown in test 1. Match? Yes

### 4. Fictional records

Starting data

~~~
Pine 2105 2.1
Amber 2101 3.4
Cedar 2103 3.1
Birch 2102 3.7
Dune 2104 2.8
~~~

Expected output

~~~
Amber 2101 3.4
Birch 2102 3.7
Cedar 2103 3.1
Dune 2104 2.8
Pine 2105 2.1
~~~

Actual output

~~~
Amber 2101 3.4
Birch 2102 3.7
Cedar 2103 3.1
Dune 2104 2.8
Pine 2105 2.1
~~~

Match? Yes

This test checks that the IDs and GPAs move with the names when the input values change.

### 5. Missing input file

Starting data was a test directory without student.txt.

Expected a clear file-open error and no success message.

Actual output

~~~
Error: could not open student.txt
~~~

Exit code 1. Match? Yes

### 6. Final restored run

Restored the assigned student.txt and ran from the submission directory. Expected and actual output matched the five records in test 1. The generated sorted_student.txt used aligned columns. Match? Yes

## Restored before final commit

- The sorted, reverse and fictional inputs were used in the temporary test directory.
- The missing-file test removed only the temporary student.txt.
- The submission directory kept the assigned student.txt.
- The final source was compiled and run again using C++17. Compilation succeeded without reported warnings.

## Explanation

### 1. Reading the file

    while (count < MAX_STUDENTS &&
           inputFile >> names[count] >> ids[count] >> gpas[count])
    {
        count++;
    }

The extraction operators read the three fields in order. The loop stops when the arrays are full or a complete record cannot be read. The same index connects the name, ID and GPA.

### 2. Insertion sort

    while (position >= 0 && names[position] > currentName)
    {
        names[position + 1] = names[position];
        ids[position + 1] = ids[position];
        gpas[position + 1] = gpas[position];
        position--;
    }

Before this loop, the program saves the current record. When Brian reaches the insertion step, the earlier names are Alex, John, Maria and Zoe. Zoe, Maria and John shift right. Brian and his values go into the slot after Alex.

For an already sorted file, the comparison is false and nothing shifts. For reverse order, each new name shifts the larger names right until it reaches its place.

### 3. Writing the file

    outputFile << left << fixed << setprecision(1);

The output uses left alignment and one decimal place for GPAs. setw applies to the next item only, so the program uses it for each column. The widths are 12, 8 and 6.

The relative filenames are resolved in the working directory. Run the program where student.txt is located. Both file-open checks stop the program if the file cannot be opened.

## How to compile and run

    g++ -std=c++17 -Wall -Wextra -pedantic sort_students.cpp -o sort_students

    or go copy it and run it in onlinegdb.com.

