//Exercise: Learn how to insert node to the front of a doubly linked list.

#include <iostream>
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
	Car* prevAddress;
} *head, *tail;

Car* CreateNewNode(int noOfcar, int CarID, string Brand, string Type, string color, int Year) //create a newnode - use for any insert
{
	Car* newnode = new Car;
	newnode->noOfcar = noOfcar;
	newnode->carID = CarID;
	newnode->Brand = Brand;
	newnode->Type = Type;
	newnode->color = color;
	newnode->year = Year;
	newnode->nextAddress = NULL;
	newnode->prevAddress = NULL;

	return newnode;
}

//Fill in at here :
void insertIntotheendoflist(int noOfcar, int CarID, string Brand, string Type, string color, int Year)
{
	Car* newnode = CreateNewNode(noOfcar, CarID, Brand, Type, color, Year);
	if (head == nullptr)
	{
		head = tail = newnode;
	}
	else
	{
		tail->nextAddress = newnode;
		newnode->prevAddress = tail;
		tail = newnode;
	}
}

//Fill in at here
void insertIntothefrontoflist(int noOfcar, int CarID, string Brand, string Type, string color, int Year)
{
	Car* newnode = CreateNewNode(noOfcar, CarID, Brand, Type, color, Year);
	if (head == nullptr)
	{
		head = tail = newnode;
	}
	else
	{
		head->prevAddress = newnode;
		newnode->nextAddress = head;
		head = newnode;
	}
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
	
	//Fill in at here: add to display size of linked list
}

//Fill in at here
void displayReversedList()
{

}

//Fill in at here
void deleteNodeFromEnd()
{

}

//Fill in at here
void deleteNodeFromFront()
{

}

//Fill in at here
int size()
{
	return sizeofLinkedList;
}

int main()
{
	head = NULL;

	//Fill in at here
	//1, 1234, "Toyota", "Red", "Vios", 2000
	insertIntotheendoflist(1, 1234, "Toyota", "Red", "Vios", 2000);
	//2, 2255, "Proton", "Blue", "X70", 2020
	insertIntotheendoflist(2, 2255, "Proton", "Blue", "X70", 2020);
	//3, 7799, "Perordua", "Yellow", "Arus", 2022
	insertIntotheendoflist(3, 7799, "Perordua", "Yellow", "Arus", 2022);
	//4, 2654, "Perordua", "Red", "Axia", 2021
	insertIntotheendoflist(4, 2654, "Perordua", "Red", "Axia", 2021);
	//5, 3554, "Honda", "Red", "Civic", 2012
	insertIntotheendoflist(5, 3554, "Honda", "Red", "Civic", 2012);

	displayList();
	cout << endl;
	displayReversedList();
	return 0;
}