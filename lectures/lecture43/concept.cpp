#include<iostream>
using namespace std;

class Employee
{
private:
    double salary;

public:
    Employee() : salary(0) {}

    void setSalary(double amount)
    {
        if (amount >= 0)
        {
            salary = amount;
        }
    }

    double getSalary() 
    {
        return salary;
    }
};

int main() {

    Employee first;

    first.setSalary(50000);

    cout << "First Employee Salary is: " << first.getSalary() << endl;

    cout << "Sab sahi chalra hai" << endl;

    return 0;
}