//Exercise: Learn how to delete node from based on keyword.

#include <iostream>
#include <string>
using namespace std;

int sizeofLinkedList = 0;

struct Car
{
	int noOfcar;
	int carID;
	string Brand;
	string Type;
	string color;
	int year;
	Car* nextAddress;
} *head;

Car* CreateNewNnode(int noOfcar, int CarID, string Brand, string Type, string color, int Year) //create a newnode - use for any insert
{
	Car* newnode = new Car;
	newnode->noOfcar = noOfcar;
	newnode->carID = CarID;
	newnode->Brand = Brand;
	newnode->Type = Type;
	newnode->color = color;
	newnode->year = Year;
	newnode->nextAddress = NULL;

	return newnode;
}
void insertIntoTheEndofList(Car* newnode)
{
	if (head == NULL)
	{
		head = newnode;
	}
	else
	{
		Car* current = head;
		while (current->nextAddress != NULL)
		{
			current = current->nextAddress;
		}
		current->nextAddress = newnode;
	}
	::sizeofLinkedList++;
}

void displayList()
{
	Car* current = head;

	while (current != NULL)
	{
		cout << current->noOfcar << ". " << current->carID << " - " << current->Brand << " - " << current->Type
			<< " - " << current->color << " - " << current->year << endl;
		current = current->nextAddress;
	}
	cout << endl << "List is ended here!" << endl << endl;
}

//Fill in at here: function - use to delete single node from linked list based on keyword
void deleteNodebasedonKeyword(string keyword)
{
	//scenario 1: list is still empty

	//scenario 2: head car name = keyword

	//scenario 3: where the keyword unable to find in first item

}

//how to search with a substring of keyword
void seachbasedonkeyword(string keyword)
{

}

int main()
{
	head = NULL;

	int noOfcar = 1, choice = 1;
	int CarID, Year;
	string Brand, Type, color;
	while (choice == 1)
	{
		cout << "Enter Car ID: ";
		cin >> CarID;
		cout << "Enter Car Brand: ";
		cin >> Brand;
		cout << "Enter Car Type: ";
		cin >> Type;
		cout << "Enter Car Color: ";
		cin >> color;
		cout << "Enter Car Year: ";
		cin >> Year;
		Car* newnode = CreateNewNnode(noOfcar, CarID, Brand, Type, color, Year);

		insertIntoTheEndofList(newnode);
		noOfcar++;

		cout << endl << "Do you still want to add a new car list item?"
			<< " 1- yes, others -No : ";
		cin >> choice;
	}

	//before delete, display list
	displayList();
	cout << endl << "The current amount of the size is " << ::sizeofLinkedList << endl;

	cout << "Do you want to delete any item based on keyword? 1 = Yes, 0 = No";
	cin >> choice;
	
	while (choice == 1 && head != NULL)
	{
		string keyword;
		//Fill in here: Calling the delete function to delete the item from the end point


		//after delete, display list again
		displayList();
		cout << endl << "The current amount of the size is " << ::sizeofLinkedList << endl;

		cout << "Do you want to delete any item based on keyword? 1 = Yes, 0 = No";
		cin >> choice;
	}

	//search based on keyword id equal to 2

	return 0;
}