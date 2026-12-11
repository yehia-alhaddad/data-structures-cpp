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
	Car* nextAddress; //first to last
	Car* prevAddress;//last to first
} *head, * tail;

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
	newnode->prevAddress = NULL; //prev also need to NULL

	return newnode;
}

//Fill in at here : function to let arrange the inserted node in an ascending order
void insertIntothefrontoflist(int noOfcar, int CarID, string Brand, string Type, string color, int Year)
{
	Car* newnode = CreateNewNnode(noOfcar, CarID, Brand, Type, color, Year);
	
	if (head == NULL)
	{
		head = tail = newnode;
	}
	else
	{
		newnode->nextAddress = head;
		head->prevAddress = newnode;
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
}

void displayReversedList()
{
	Car* current = tail;

	while (current != NULL)
	{
		cout << current->noOfcar << ". " << current->carID << " - " << current->Brand << " - " << current->Type
			<< " - " << current->color << " - " << current->year << endl;
		current = current->prevAddress;
	}
	cout << endl << "List is ended here!" << endl << endl;
}

int main()
{
	head = NULL;

	srand(time(0));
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
		

		//Fill in at here: calling the insert into a sorted list function
		insertIntothefrontoflist(noOfcar, CarID, Brand, Type, color, Year);
		noOfcar++;

		cout << endl << "Do you still want to add a new car list item? 1- yes, others -No : ";
		cin >> choice;
	}

	displayList();
	cout << endl;
	displayReversedList();
	return 0;
}