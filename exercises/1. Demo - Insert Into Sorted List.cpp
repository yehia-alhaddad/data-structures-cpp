//Exercise: Learn how to insert node to a sorted list.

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

//Fill in at here : function to let arrange the inserted node in an ascending order
void insertIntoASortedList(int noOfcar, int CarID, string Brand, string Type, string color, int Year)
{
	Car* newnode = CreateNewNnode(noOfcar, CarID, Brand, Type, color, Year);
	if (head == NULL) //scenario 1: list still empty
	{
		head = newnode;
	}
	else if (newnode->carID <= head->carID) //scenario 2: list not empty and current insert value smaller than head value
	{
		newnode->nextAddress = head;
		head = newnode;
	}
	else // scenario 3 & 4: list not empty, value more than head value
	{
		Car* current = head->nextAddress;
		Car* previous = head;

		while (current != NULL)
		{
			if (newnode->carID <= current->carID)
			{
				break;
			}
			previous = current;
			current = current->nextAddress;
		}
		previous->nextAddress = newnode;
		newnode->nextAddress = current;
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


int main()
{
	head = NULL;

	//Fill in at here: calling the insert into a sorted list function
	insertIntoASortedList(1, 2255, "Proton", "Blue", "X70", 2020);
	insertIntoASortedList(2, 4536, "Toyota", "Red", "Yaris", 2019);
	insertIntoASortedList(3, 1234, "Toyota", "Red", "Vios", 2000);
	insertIntoASortedList(4, 7799, "Perordua", "Yellow", "Arus", 2022);
	insertIntoASortedList(5, 1255, "Perordua", "Yellow", "Axia", 2001);
	insertIntoASortedList(6, 6758, "Proton", "Blue", "X50", 2021);
	displayList();
	return 0;
}