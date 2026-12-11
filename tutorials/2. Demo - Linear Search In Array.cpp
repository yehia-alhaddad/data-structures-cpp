//Exercise 5: How to implement the linear search algorithm in the array searching part.

#include <iostream>
#include <string>
#include <chrono> //time library
using namespace std;
using namespace std::chrono;

//function to do it
int LinearSearch(int array1[], int size, int searchValue)
{
	for (int index = 0; index < size; index++)
	{
		if (array1[index] == searchValue)
		{
			return index; //display in which index column
		}
	}
	return -1; //not in the list
}
int main()
{
	int dataset[] = { 1, 1, 1, 2, 2, 3, 3, 3, 3, 4, 5, 5, 6, 6, 6, 9, 9, 10, 14, 17, 22, 30, 31, 33, 33, 34, 37, 44, 45, 48, 49, 66, 66, 77, 77, 80, 88, 88, 88, 118, };
	int searchValue = 0;
	cout << "Enter a search value: ";
	cin >> searchValue;

	auto start = high_resolution_clock::now();
	int indexResult = LinearSearch(dataset, size(dataset), searchValue);
	if (indexResult != -1)
	{
		cout << searchValue << " is in the column index of " << indexResult << endl;
	}
	else
	{
		cout << searchValue << " is not in the list here! " << endl;
	}
	auto stop = high_resolution_clock::now();
	//calculate the execution time
	auto duration = duration_cast<microseconds>(stop - start);
	cout << "Time taken by linear search algorithm : ";
	cout << duration.count() << " microseconds. " << endl;
	return 0;
}