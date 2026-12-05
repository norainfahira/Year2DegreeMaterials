#include "StudentResult.h" //Part B - Task 1

using namespace std;

//Part B - Task 2
StudentResult::StudentResult() : studentId("UNASSIGNED"), name("Unknown"), mark(0)
{
}

//Part B - Task 3
bool StudentResult::setRecord(const string& id, const string& studentName, double studentMark)
{
    if (id.empty() || studentName.empty() || studentMark < 0 || studentMark > 100)
    {
        return false;
    }

    studentId = id;
    name = studentName;
    mark = studentMark;

    return true;
}

string StudentResult::getId() const { return studentId; }
string StudentResult::getName() const { return name; }
double StudentResult::getMark() const { return mark; }

//Part B - Task 4
char StudentResult::getGrade() const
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

//Part B - Task 5
bool StudentResult::hasPassed() const
{
    if (mark >= 50)
    {
        return true;
    }
    else
    {
        return false;
    }
}