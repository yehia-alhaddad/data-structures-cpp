//Exerise 2: how to insert to the front of list (commonly use for stack idea)

#include <iostream>
using namespace std;

struct car
{

};

car* createNewNode(int carID, string carBrand, string carColor, string carType, int year)
{

}

void displayLinkedListItem(car* head)
{

}

//only this part will be the different.
car* InsertToFrontOfList(car* head, int carID, string carBrand, string carColor, string carType, int year)
{

}

int main()
{
	car* head = NULL;

	head = InsertToFrontOfList(head, 1234, "Toyota", "Red", "Vios", 2000);
	head = InsertToFrontOfList(head, 2255, "Proton", "Blue", "X70", 2020);
	head = InsertToFrontOfList(head, 7799, "Perordua", "Yellow", "arus", 2022);

	displayLinkedListItem(head);
	return 0;
}