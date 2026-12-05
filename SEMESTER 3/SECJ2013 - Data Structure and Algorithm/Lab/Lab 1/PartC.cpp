#include <iostream>
#include <fstream>
#include <iomanip>
#include "StudentResult.h"

using namespace std;

const int MAX_STUDENTS = 50; //Task 4

int main()
{
    ifstream inputFile("students.txt"); //Task 1
    if(!inputFile)
    {
        cout << "Input file failed to open." << endl; //Task 2
        return 1;
    }

    //Task 4
    StudentResult students[MAX_STUDENTS];
    int count = 0;

    int rejected = 0;
    string id, name;
    double mark;

    //Task 3
    while (inputFile >> id >> name >> mark)
    {
        //Task 6
        if (count >= MAX_STUDENTS)
        {
            cout << "Array is full." << endl;
        }

        //Task 5
        if (students[count].setRecord(id, name, mark))
        {
            count++;
        }
        else
        {
            rejected++;
            cout << id << " " << name << " " << mark << " is rejected." << endl;
            cout << endl;
        }

    }
    inputFile.close();

    //file handling rules
    if (count == 0)
    {
        cout << "No valid records" << endl;
        return 0;
    }

    //Task 8
    double sum = 0;
    double average;
    double highest = students[0].getMark();
    int passed = 0;

    for (int i=0; i<count; i++)
    {
        sum += students[i].getMark();

        if (students[i].getMark() > highest)
        {
            highest = students[i].getMark();
        }

        if (students[i].hasPassed())
        {
            passed++;
        }
    }

    average = sum/count;

    //Task 7
    cout << fixed << setprecision(2);

    cout << "STUDENT RESULT REPORT" << endl;
    cout << endl;
    cout << left << setw(10) << "ID" << setw(15) << "NAME" << setw(8) << "MARK" << setw(8) << "GRADE" << setw(8) << "STATUS" << endl;
    
    for (int i=0; i<count; i++)
    {
        cout << left << setw(10) << students[i].getId()
                << setw(15) << students[i].getName()
                << setw(8) << students[i].getMark()
                << setw(8) << students[i].getGrade()
                << setw(8) << (students[i].hasPassed() ? "PASS" : "FAIL") << endl;
    }

    cout << endl;
    cout << "Valid records: " << count << endl;
    cout << "Rejected records: " << rejected << endl;
    cout << "Average mark: " << average << endl;
    cout << "Highest mark: " << highest << endl;
    cout << "Number passed: " << passed << endl;
    cout << endl;
    
    //Task 9
    ofstream outputFile("results.txt");
    if (!outputFile)
    {
        cout << "Output file failed to open." << endl;
        return 1;
    }

    //Task 10
    outputFile << fixed << setprecision(2);
    outputFile << "STUDENT RESULT REPORT" << endl;
    outputFile << endl;
    outputFile << left << setw(10) << "ID" << setw(15) << "NAME" << setw(8) << "MARK" << setw(8) << "GRADE" << setw(8) << "STATUS" << endl;
    
    for (int i=0; i<count; i++)
    {
        outputFile << left << setw(10) << students[i].getId()
                    << setw(15) << students[i].getName()
                    << setw(8) << students[i].getMark()
                    << setw(8) << students[i].getGrade()
                    << setw(8) << (students[i].hasPassed() ? "PASS" : "FAIL") << endl;
    }

    outputFile << endl;
    outputFile << "Valid records: " << count << endl;
    outputFile << "Rejected records: " << rejected << endl;
    outputFile << "Average mark: " << average << endl;
    outputFile << "Highest mark: " << highest << endl;
    outputFile << "Number passed: " << passed << endl;
    outputFile << endl;

    outputFile.close();

    system("pause");
    return 0;
}