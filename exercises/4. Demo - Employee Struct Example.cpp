//Exercise 4: Differentiate between class and struct

#include<iostream>
using namespace std;

struct Employee //using default access mode is public
{
private:
	int age = 19;
	string name = "Ali";

public:
	//constructor
	Employee()
	{
	}
	Employee(int age, string name)
	{
		this->age = age;
		this->name = name;
	}
	//operations
	void setName(string name);
	string getName();
	void setAge(int age)
	{
		this->age = age;
	}
	int getAge()
	{
		return age;
	}

	//destructor
	~Employee()
	{
		cout << name << " is deleted now! " << endl;
	}
};
void Employee::setName(string name)
{
	this->name = name;
}

string Employee::getName()
{
	return name;
}
int main()
{
	Employee employee1;
	cout << employee1.getName() << " is " << employee1.getAge() << " years old!" << endl;

	Employee * employee2 = new Employee;
	cout << employee2->getName() << " is " << employee2->getAge() << " years old!" << endl;
	return 0;
}