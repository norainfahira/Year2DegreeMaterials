#include <iostream>
#include <iomanip>
#include <fstream>
#include "StudentResult.h"

using namespace std;

bool isValidMark(double mark);
char determineGrade(double mark);
void calculateStatistics(const double marks[], int count, double& average, double& highest);

const int MAX_STUDENTS = 50; //Task 4 Part C

int main()
{
    // Part A
    const int SIZE = 5;
    double marks [SIZE] = {85, 72, 64, 49, 90}; //Task 1

    cout << fixed << setprecision(2);

    //Task 2
    cout << "Mark   Grade" << endl;

    for (int i = 0; i < SIZE; i++)
    {
        cout << marks[i] << "  " << determineGrade(marks[i]) << endl;
    }

    //Task 3
    double average;
    double highest;
    
    calculateStatistics(marks, SIZE, average, highest);

    cout << endl;
    cout << "Average = " << average << endl;
    cout << "Highest = " << highest << endl;

    //Task 4
    cout << endl;
    cout << "Is -5 a valid marks ? " << (isValidMark(-5)? "YES" : "NO") << endl;
    cout << "Is 105 a valid marks ? " << (isValidMark(105)? "YES" : "NO") << endl;

    //Task 5
    calculateStatistics(marks, 0, average, highest);

    cout << endl;
    cout << "Count = 0, "<< endl;
    cout << "Average = " << average << endl;
    cout << "Highest = " << highest << endl;

    cout << endl;

    // Part B
    StudentResult student;

    cout << "Default: " << student.getId() << ", " << student.getName() << ", " << student.getMark() << endl;
    cout << endl;
    
    cout << boolalpha;

    //valid
    bool accepted = student.setRecord("A001", "Nur Aina", 85);
    cout << "Valid update accepted ? " << accepted << endl;

    //invalid
    accepted = student.setRecord("A001", "Nur Aina", 120);
    cout << "Invalid update accepted ? " << accepted << endl;
    
    cout << endl;
    cout << "Stored Mark : " << student.getMark() << endl;
    cout << "Grade : " << student.getGrade() << endl;
    cout << "Passed ? " << student.hasPassed() << endl;
    cout << endl;

    // Part C 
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
    highest = students[0].getMark();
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

bool isValidMark(double mark)
{
    if (mark >= 0 && mark <=100)
    {
        return mark;
    }
    else
    {
        return false;
    }
}

char determineGrade(double mark)
{
    if (mark >= 80) 
    {
        return 'A';
    }
    else if (mark >= 70 && mark < 80)
    {
        return 'B';
    }
    else if (mark >= 60 && mark < 70)
    {
        return 'C';
    }
    else if (mark >= 50 && mark < 60)
    {
        return 'D';
    }
    else
    {
        return 'F';
    }

}

void calculateStatistics(const double marks[], int count, double& average, double& highest)
{
    if(count <= 0)
    {
        average = 0;
        highest = 0;
        return;
    }

    double sum = 0;
    highest = marks[0];
    
    for (int i=0; i < count; i++)
    {
        sum += marks[i];

        if (marks[i] > highest)
        {
            highest = marks[i];
        }
    }

    average = sum / count;
}
