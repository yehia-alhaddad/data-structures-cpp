//Exerise 4: delete from the front and delete from the end

#include <iostream>
using namespace std;

int size = 0;

struct car
{
	int carID; //data
	string carBrand;
	string carType;
	string carColor;
	int year;
	car* nextaddress; //pointer
};
car* createNewNode(int carID, string carBrand, string carColor, string carType, int year)
{
	//1. create structure in the heap location
	car* newnode = new car;

	//2. assigning the data into the node
	newnode->carID = carID;
	newnode->carBrand = carBrand;
	newnode->carColor = carColor;
	newnode->carType = carType;
	newnode->year = year;
	newnode->nextaddress = NULL; //always start with NULL first in newnode

	//3. return back the new created node to the other function
	return newnode;
}
void displayLinkedListItem(car* head)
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
car* InsertToFrontOfList(car* head, int carID, string carBrand, string carColor, string carType, int year)
{
	//call the create function to create a new node
	car* newnode = createNewNode(carID, carBrand, carColor, carType, year);

	//add to the list
	if (head == NULL)
	{
		head = newnode;
	}
	else //list not empty?
	{
		newnode->nextaddress = head;
		head = newnode;
	}

	::size++;

	return head;
}
int sizeOfLinkedList(car* head)
{
	int i = 0;
	car* current = head;
	while (current != NULL)
	{
		i++;
		current = current->nextaddress;
	}
	return i;
}

//how to delete from the front
car * deleteFromFront(car * head)
{
	//check whether linked list is empty or not?
	if (head == NULL)
	{
		cout << "List already empty! No deletion is needed here!" << endl;
		return head;
	}	

	car* current = head;
	head = head->nextaddress;
	cout << "Deleted: Car of " << current->carBrand << endl;
	delete current;
	::size--;
	return head;
}

//how to delete form the end
car* deleteFromEnd(car* head)
{
	if (head == NULL)
	{
		cout << "List already empty!" << endl;
		return head;
	}
	car* current = head;
	car* prev = NULL;
	while (current->nextaddress != NULL)
	{
		prev = current;
		current = current->nextaddress;
	}
	if (prev == NULL)
		head = NULL;
	else
		prev->nextaddress = NULL;
	
	cout << "Deleted: Car of " << current->carBrand << endl;
	::size--;
	return head;
}

int main()
{
	car* head = NULL;

	head = InsertToFrontOfList(head, 1234, "Toyota", "Red", "Vios", 2000);
	head = InsertToFrontOfList(head, 2255, "Proton", "Blue", "X70", 2020);
	head = InsertToFrontOfList(head, 7799, "Perordua", "Yellow", "arus", 2022);

	displayLinkedListItem(head);
	cout << "The size of this linked list = "
		<< sizeOfLinkedList(head) << endl;
	cout << "The size of this linked list = "
		<< ::size << endl;

	//delete from front example
	//head = deleteFromFront(head);
	////cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	//head = deleteFromFront(head);
	////cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	//head = deleteFromFront(head);
	////cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	//head = deleteFromFront(head);
	////cout << "The size of this linked list = " << ::size << endl;

	//delete from end example
	head = deleteFromEnd(head);
	cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	head = deleteFromEnd(head);
	cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	head = deleteFromEnd(head);
	cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	head = deleteFromEnd(head);
	cout << "The size of this linked list = " << sizeOfLinkedList(head) << endl;
	return 0;
}