//Exercise 5: 
//1. learn how to read the csv content and put into linked list
//2. how we going to make use of struct and class in linked list
#include<iostream>
#include <fstream>
#include<string>
using namespace std;

struct car
{
	int carID; //data
	string carBrand;
	string carType;
	string carColor;
	int year;
	car* nextaddress; //pointer
};
class CarList
{
	car* head = NULL; //list start from empty
	int size = 0;
public:
	CarList() {};

	//methods: create newnode, insert and delete method & display & getsize
	car* createNewNode(int carID, string carBrand, string carColor, string carType, int year)
	{
		car* newnode = new car;
		newnode->carID = carID;
		newnode->carBrand = carBrand;
		newnode->carColor = carColor;
		newnode->carType = carType;
		newnode->year = year;
		newnode->nextaddress = NULL;
		return newnode;
	}
	void InsertToFront(int carID, string carBrand, string carColor, string carType, int year)
	{
		car* newnode = createNewNode(carID, carBrand, carColor, carType, year);
		if (head == NULL)
		{
			head = newnode;
		}
		else //list not empty?
		{
			newnode->nextaddress = head;
			head = newnode;
		}
		size++;
	}
	void InsertToEnd(int carID, string carBrand, string carColor, string carType, int year)
	{
		car* newnode = createNewNode(carID, carBrand, carColor, carType, year);
		if (head == NULL)
		{
			head = newnode;
		}
		else
		{
			car* current = head;
			while (current->nextaddress != NULL) //this is to find which one is the last node
			{
				current = current->nextaddress;
			}
			current->nextaddress = newnode;
		}
		size++;
	}
	void DisplayCarList()
	{
		car* current = head;
		while (current != NULL) //is it end of the list?
		{
			cout << current->carBrand << " - ";
			cout << current->year << endl;
			current = current->nextaddress; //move until the end
		}
		cout << "List is ended here!" << endl << endl;
	}
};
int main()
{
	string carID; string carBrand;
	string carColor; string carType; 
	string year;

	//create the carlist object
	CarList carlist1;

	//read the carlist.csv file and bring it to the linked list carlist
	ifstream file("carlist.csv"); //open file

	while (file.good())
	{
		getline(file, carID, ',');
		if (carID == "")
		{
			break;
		}
		getline(file, carBrand, ',');
		getline(file, carColor, ',');
		getline(file, carType, ',');
		getline(file, year);

		carlist1.InsertToEnd(stoi(carID), carBrand, carColor, carType, stoi(year));
	}

	carlist1.DisplayCarList();
	return 0;
}