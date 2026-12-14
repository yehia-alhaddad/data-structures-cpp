//Exercise 6: How to implement the binary search algorithm in the array searching part.

#include <iostream>
#include <string>
#include <chrono> //time library
using namespace std;
using namespace std::chrono;

//function to do it
int BinarySearch(int array1[], int size, int searchValue)
{
	int lastIndex = size - 1;
	int firstIndex = 0;

	while (firstIndex <= lastIndex)
	{
		int midIndex = (firstIndex + lastIndex) / 2;

		if (array1[midIndex] == searchValue)
		{
			return midIndex;
		}

		if (array1[midIndex] < searchValue)
		{
			firstIndex = midIndex + 1;
		}
		else
		{
			lastIndex = midIndex - 1;
		}
	}
	return -1;
}
int main()
{
	int dataset[] = { 1, 1, 1, 2, 2, 3, 3, 3, 3, 4, 5, 5, 6, 6, 6, 9, 9, 10, 14, 17, 22, 30, 31, 33, 33, 34, 37, 44, 45, 48, 49, 66, 66, 77, 77, 80, 88, 88, 88, 118, };
	int searchValue = 0;
	cout << "Enter a search value: ";
	cin >> searchValue;

	auto start = high_resolution_clock::now();
	int indexResult = BinarySearch(dataset, size(dataset), searchValue);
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
	cout << "Time taken by Binary Search algorithm : ";
	cout << duration.count() << " microseconds. " << endl;
	return 0;
}