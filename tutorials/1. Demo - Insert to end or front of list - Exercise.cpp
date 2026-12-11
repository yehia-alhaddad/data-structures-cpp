//Exercise 1: Insert into the end of list (queue concept)
#include <iostream>
using namespace std;

//step 1: define the structure for your data set
struct car
{

};

//how we going to build a new item(node) to attach in linked list later.
car * createNewNode(int carID, string carBrand, string carColor, string carType, int year)
{

}

//how we going to attach the new item(node) into the end of the list
car* insertToTheEndList(car * head, int carID, string carBrand, string carColor, string carType, int year)
{

}

//how we going to display the list items one by one;
void displayLinkedListItem(car * head)
{

}

int main()
{
	//step 2: always ensure start with empty list first
	car* head = NULL;

	head = insertToTheEndList(head, 1234, "Toyota", "Red", "Vios", 2000);
	head = insertToTheEndList(head, 2255, "Proton", "Blue", "X70", 2020);
	head = insertToTheEndList(head, 7799, "Perordua", "Yellow", "arus", 2022);

	displayLinkedListItem(head);
	return 0;
}