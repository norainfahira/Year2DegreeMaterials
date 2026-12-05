#include <iostream>
#include <iomanip>

using namespace std;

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

int main()
{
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
    cout << "Higesht = " << highest << endl;

    cout << endl;

    system("pause");
    return 0;
}