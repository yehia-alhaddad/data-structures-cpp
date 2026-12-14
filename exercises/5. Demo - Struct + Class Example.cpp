//Exercise 5: Understand when to use a struct, when to use a class

#include <iostream>
using namespace std;

//grouping the data fields in single struct
struct EmployeeItem
{
	string name;
	int age;
};

//class - using for making the list of item - actions
class EmployeeList
{
	EmployeeItem newItem;

public: 
	EmployeeList() {};
	EmployeeList(int age, string name)
	{
		newItem.name = name;
		newItem.age = age;
	}
	void display()
	{
		cout << newItem.name << " is " << newItem.age << " years old!" << endl;
	}
	~EmployeeList() { cout <<"Deleted item: " << newItem.name << endl; }
};

int main()
{
	EmployeeList* list1 = new EmployeeList(24, "Hassan");
	list1->display();

	delete list1;
	return 0;
}