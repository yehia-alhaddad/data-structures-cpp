//Exercise: Learn how to insert node to a specific location.

#include <iostream>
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

//Fill in at here : function to let user choose a location to insert a node
void insertIntoTheSpecificLocationofList(int noOfcar, int CarID, string Brand, string Type, string color, int Year, int chosen_index)
{
	Car* newnode = CreateNewNnode(noOfcar, CarID, Brand, Type, color, Year);

	if (head == NULL) //scenario 1 = list is empty
	{
		head = newnode;
	}
	else if (chosen_index <= 0) //scenario 2 - list not empty but first location - so use insert to the front of list
	{
		newnode->nextAddress = head;
		head = newnode;
	}
	else
	{
		//Scenario 3 & 4: middle of the list or last of the list	
		Car* current = head->nextAddress;//current refer to second node
		Car* previous = head;

		int currentindex = 1;
		//ask whether current reach to the end or not
		while (current != NULL)
		{
			if (chosen_index == currentindex)
			{
				break;
			}
			previous = current;
			current = current->nextAddress;
			currentindex++;
		}
		previous->nextAddress = newnode; //make previous item link to the new item
		newnode->nextAddress = current; //make the new item link to current item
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


int main()
{
	head = NULL;

	//Fill in at here: calling the insert into specific location function
	insertIntoTheSpecificLocationofList(1, 2255, "Proton", "Blue", "X70", 2020, 0);
	insertIntoTheSpecificLocationofList(2, 4536, "Toyota", "Red", "Yaris", 2019, 0);
	insertIntoTheSpecificLocationofList(3, 1234, "Toyota", "Red", "Vios", 2000, 1);
	insertIntoTheSpecificLocationofList(4, 7799, "Perordua", "Yellow", "Arus", 2022, 3);
	insertIntoTheSpecificLocationofList(5, 1255, "Perordua", "Yellow", "Axia", 2001, 3);
	insertIntoTheSpecificLocationofList(6, 6758, "Proton", "Blue", "X50", 2021, 3);

	displayList();
	return 0;
}