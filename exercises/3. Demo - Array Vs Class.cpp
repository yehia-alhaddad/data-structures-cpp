//Exercise 3: Learn how to declare an array by using class

#include<iostream>
using namespace std;

class Employee
{
	int age = 21;
	string employeeName = "Ali";

public:
	Employee() { cout << employeeName << " object with age " << age << "is created now!" << endl; }
	Employee(int age, string employeeName)
	{
		this->age = age;
		this->employeeName = employeeName;
		cout << employeeName << " object with age " << age << " is created now!" << endl;
	}
	void setName(string employeeName)
	{
		this->employeeName = employeeName;
	}
	string getName() { return employeeName; }
	void setAge(int age);
	int getAge();
	~Employee() { cout << "Object " << employeeName << " is deleted now!" << endl; }
};
//external write the function to override the empty function in class.
void Employee::setAge(int age) { this->age = age; }
int Employee::getAge() { return age; }

int main()
{
	string name[3] = { "Gyson", "Tyson", "Iron" }; //static array
	int age[3] = { 23, 56, 34 };

	string name1[3] = { "Apple", "Orange", "Chocolate" }; //dynamic array
	int age1[3] = { 35, 19, 27 };

	//static array in stack
	Employee empList1[3];

	for (int i = 0; i < size(empList1); i++)
	{
		empList1[i].setName(name[i]);
		empList1[i].setAge(age[i]);
	}

	for (int i = 0; i < size(empList1); i++)
	{
		cout << empList1[i].getName() << " is " << empList1[i].getAge() << " years old!" << endl;
	}

	//dynamic array in heap
	int count = 3;
	Employee* empList2 = new Employee[count];

	for (int i = 0; i < count; i++)
	{
		empList2[i].setName(name1[i]);
		empList2[i].setAge(age1[i]);
	}

	for (int i = 0; i < count; i++)
	{
		cout << empList2[i].getName() << " is " << empList2[i].getAge() << " years old!" << endl;
	}

	delete[] empList2;
	return 0;
}