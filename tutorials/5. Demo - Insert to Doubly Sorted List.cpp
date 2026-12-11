//Exercise 8: Learn how to sort the list in doubly linked list during insert time.

#include <iostream>
#include <string>
using namespace std;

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

void InsertIntoSortedList(int noOfcar, int CarID, string Brand, string Type, string color, int Year)
{
	Car* newnode = CreateNewNode(noOfcar, CarID, Brand, Type, color, Year);

	//situation 1: list empty
	if (head == NULL)
	{
		head = tail = newnode;
	}
	//situation 2: smaller number / equal to the head number - insert to the front
	else if (CarID <= head->carID)
	{
		head->prevAddress = newnode;
		newnode->nextAddress = head;
		head = newnode;
	}
	//situation 3: bigger number than the last number - insert to the end using tail (efficiency - O(N) -> o(1))
	else if (CarID >= tail->carID)//3 ->5 ->7
	{
		newnode->prevAddress = tail;
		tail->nextAddress = newnode;
		tail = newnode;
	}
	//situation 4: insert into the middle,means value >head and value < tail
	else
	{
		Car* current = head->nextAddress;
		while (current != NULL) //O(N) -middle (4), but end of the list should be O(1) -(3)
		{
			if (CarID <= current->carID)
			{
				current->prevAddress->nextAddress = newnode;
				newnode->nextAddress = current;
				newnode->prevAddress = current->prevAddress;
				current->prevAddress = newnode;
				break;
			}
			current = current->nextAddress;
		}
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

//function:Search Based on KeyWord
void SearchBasedOnKeyWord(string keyword)
{
	Car* current = head;
	while (current != NULL) //display the exact thing
	{
		//if (keyword == current->Brand)
		if(current->Brand.find(keyword) != string::npos) //string::npos means the largest size of a string
		{
			cout << current->carID << ". " << current->Brand << " " << current->Type << endl;
		}
		current = current->nextAddress;
	}
	cout << "List ended here!" << endl;
}

int main()
{
	head = tail = NULL;

	InsertIntoSortedList(5, 12345, "Toyota", "Vios", "Red", 2021);
	InsertIntoSortedList(1, 33557, "Proton", "Saga", "White", 2011);
	InsertIntoSortedList(7, 33448, "Honda", "City", "Red", 2021);
	InsertIntoSortedList(2, 99007, "Honda", "Civic", "Blue", 2019);
	InsertIntoSortedList(15, 34453, "Toyota", "Vios", "Yellow", 2021);
	InsertIntoSortedList(3, 9954, "Toyota", "Rush", "Red", 2021);
	InsertIntoSortedList(4, 66734, "Perodua", "Axia", "Orange", 2001);
	InsertIntoSortedList(12, 34533, "Perodua", "Aruz", "Black", 2009);

	displayList();

	int answer; string word;
	cout << "Do you want to search any item from the list? 1 - yes, 0 is No: ";
	cin >> answer;
	cin.ignore();
	while (answer)
	{
		if (answer == 1)
		{
			cout << "Enter your keyword: ";
			getline(cin, word);
			SearchBasedOnKeyWord(word);
		}
		cout << "Do you still want to search any other item from the list? 1 - yes, 0 is No: ";
		cin >> answer;
		cin.ignore();
	}

	return 0;
}
