//Last Exercise: get some idea on what is linked list?
#include <iostream>
using namespace std;

//make linked list for storing 2 flower information
struct Flower // a node
{
	int FlowerID;
	string FlowerName;
	Flower* nextaddress;
};

int main()
{
	Flower* flower1 = new Flower; //1 single independent node
	flower1->FlowerID = 5;
	flower1->FlowerName = "Sunflower";
	flower1->nextaddress = NULL;

	Flower* flower2 = new Flower; //1 single independent node
	flower2->FlowerID = 3;
	flower2->FlowerName = "Rose";
	flower2->nextaddress = NULL;

	flower2->nextaddress = flower1; //join 2 independent item become 1 simple list

	//display
	Flower* temp = flower2;

	while (temp != NULL)
	{
		cout << temp->FlowerID << " - " ;
		cout << temp->FlowerName << endl;
		temp = temp->nextaddress;
	}

	return 0;
}