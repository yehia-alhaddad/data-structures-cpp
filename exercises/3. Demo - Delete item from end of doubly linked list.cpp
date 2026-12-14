//Exercise: Learn how to delete node from the end of list (tail).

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
	newnode->prevAddress = NULL;
	return newnode;
}
void insertIntoTheEndofList(Car* newnode)
{
	if (head == NULL)
	{
		head = tail = newnode;
	}
	else
	{
		tail->nextAddress = newnode;
		newnode->prevAddress = tail;
		tail = newnode;
	}
	sizeofLinkedList++;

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

//Fill in at here: function - use to delete single node from linked list
void deleteNodeFromEnd() //o(N) -> o(1)
{
	if (head == NULL)
	{
		cout << "Empty List!" << endl;
		return;
	}
	Car* current = tail;
	tail = tail->prevAddress;

	if (tail == NULL)
	{
		head = NULL;
	}
	else
	{
		tail->nextAddress = NULL;
	}
	cout << "Deleted id: " << current->carID << endl;
	delete current;
	::sizeofLinkedList--;
}

void displayReverseList()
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

	//Fill in at here: Calling the delete function to delete the item from the tail point (ending of the list)
	displayList();
	cout << endl;
	deleteNodeFromEnd();
	displayList();
	displayReverseList();
	cout << endl;

	deleteNodeFromEnd();
	displayList();
	displayReverseList();
	cout << endl;
	deleteNodeFromEnd();
	displayList();
	displayReverseList();
	cout << endl;
	deleteNodeFromEnd();
	displayList();
	displayReverseList();
	cout << endl;
	return 0;
}