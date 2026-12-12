#include "../include/SharedPtr.h"
#include "../include/WeakPtr.h"
#include <iostream>

class Company;

class Person
{
public:
    WeakPtr<Company> company;

    Person()
    {
        std::cout << "Person created\n";
    }

    ~Person()
    {
        std::cout << "Person destroyed\n";
    }
};

class Company
{
public:
    SharedPtr<Person> person;

    Company()
    {
        std::cout << "Company created\n";
    }

    ~Company()
    {
        std::cout << "Company destroyed\n";
    }
};

int main()
{
    SharedPtr<Person> p(new Person());
    SharedPtr<Company> c(new Company());

    p->company = c;
    c->person = p;

    return 0;
}
// g++ -std=c++17 -Wall -Wextra -Wpedantic tests/CircularOwnership.cpp -o CircularOwnership.exe
//.\CircularOwnership.exe
