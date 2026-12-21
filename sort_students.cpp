#include <fstream>    // fstream (read and write files)
#include <iomanip>    // setw, left, fixed, setprecision
#include <iostream>   // cout, cerr
#include <string>     // string
using namespace std;

int main()
{
    // Each array has room for the five practice records.
    const int MAX_STUDENTS = 5;
    const int NAME_WIDTH = 12;
    const int ID_WIDTH = 8;
    const int GPA_WIDTH = 6;

    // The same slot in each array belongs to the same student.
    string names[MAX_STUDENTS];
    int ids[MAX_STUDENTS];
    double gpas[MAX_STUDENTS];
    int count = 0;

    // 1. Open the input file and stop if it cannot be opened.
    fstream inputFile("student.txt", ios::in);
    if (!inputFile)
    {
        cerr << "Error: could not open student.txt" << endl;
        return 1;
    }

    // 2. Read one complete record at a time.
    while (count < MAX_STUDENTS &&
           inputFile >> names[count] >> ids[count] >> gpas[count])
    {
        count++;
    }
    inputFile.close();

    if (count != MAX_STUDENTS)
    {
        cerr << "Error: could not read five complete records." << endl;
        return 1;
    }

    // 3. Use insertion sort to arrange names from A to Z.
    for (int i = 1; i < count; i++)
    {
        // Save all three fields before shifting other records.
        string currentName = names[i];
        int currentId = ids[i];
        double currentGpa = gpas[i];
        int position = i - 1;

        // Move larger names and their matching values to the right.
        while (position >= 0 && names[position] > currentName)
        {
            names[position + 1] = names[position];
            ids[position + 1] = ids[position];
            gpas[position + 1] = gpas[position];
            position--;
        }

        // Put the saved record into the open slot.
        names[position + 1] = currentName;
        ids[position + 1] = currentId;
        gpas[position + 1] = currentGpa;
    }

    // 4. Open the output file.
    fstream outputFile("sorted_student.txt", ios::out | ios::trunc);
    if (!outputFile)
    {
        cerr << "Error: could not open sorted_student.txt" << endl;
        return 1;
    }

    // setw applies to the next item only, so repeat it for each column.
    outputFile << left << fixed << setprecision(1);
    for (int i = 0; i < count; i++)
    {
        outputFile << setw(NAME_WIDTH) << names[i]
                   << setw(ID_WIDTH) << ids[i]
                   << setw(GPA_WIDTH) << gpas[i] << endl;
    }
    outputFile.close();

    if (!outputFile)
    {
        cerr << "Error: could not write sorted_student.txt" << endl;
        return 1;
    }

    cout << "Sorted " << count << " records." << endl;
    return 0;
}
