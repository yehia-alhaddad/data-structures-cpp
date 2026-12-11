#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Flower
{
	int FlowerId;
	string FlowerName;
	string FlowerColor;

public:
	Flower()
	{
		FlowerId = -1;
		FlowerName = "Rose";
		FlowerColor = "Red";
	}
	Flower(int FlowerId, string FlowerName, string FlowerColor)
	{
		this->FlowerId = FlowerId;
		this->FlowerName = FlowerName;
		this->FlowerColor = FlowerColor;
	}
	void setFlowerInfo(int FlowerId, string FlowerName, string FlowerColor)
	{
		this->FlowerId = FlowerId;
		this->FlowerName = FlowerName;
		this->FlowerColor = FlowerColor;
	}
	void printFlower()
	{
		cout << "|\t\t";
		cout << FlowerId << "\t|\t";
		cout << FlowerName << "\t";
		if (FlowerName.length() < 8)
		{
			cout << "\t";
		}
		cout << "|\t";
		cout << FlowerColor << "\t\t|\t" << endl;
	}
	int getFlowerId()
	{
		return FlowerId;
	}
	~Flower()
	{
		cout << "Deleted: Flower - " << FlowerName << endl;
	}
};

int main()
{
	int id;
	string FlowerId; string FlowerName; string FlowerColor;
	Flower flower1[100];
	int i = 0;

	ifstream file("flowerlist.csv");

	while (file.good())
	{
		getline(file, FlowerId, ',');
		if (FlowerId == "")
		{
			break;
		}
		getline(file, FlowerName, ',');
		getline(file, FlowerColor);

		flower1[i].setFlowerInfo(stoi(FlowerId), FlowerName, FlowerColor);
		i++;
	}

	cout << endl;
	cout << "Flower List from Excel Sheet to Static Array as below: " << endl;
	cout << string(73, '-') << endl <<endl;
	cout << "|\tFlower ID\t|\tFlower Name\t|\tFlower Color\t|\t" << endl;
	cout << string(73, '-') << endl << endl;
	for (int i = 0; i < 100; i++)
	{
		if (flower1[i].getFlowerId() == -1)
		{
			break;
		}
		flower1[i].printFlower();
	}
	cout << string(73, '-') << endl << endl;
	cout << endl << endl;
	return 0;
}