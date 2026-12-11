//forth tutorial: learn how to use a insertion sort algo in the array
#include <iostream>
#include <chrono> // get current time library
using namespace std;
using namespace std::chrono;

int main()
{
	int billy[] = { 2 , 16 , 40 , 12071, 51 , 77 }; //big o notation (worst) = n * n
	int key = 0;
	int colindex = 0;

	// Get starting timepoint
	auto start = high_resolution_clock::now(); //current start time

	//we need to do the changes of the algorithm become insertion sort algorithm
	for (int round = 1; round < size(billy); round++)
	{
		cout << "Round " << round << " : ";
		colindex = round;
		key = billy[colindex];

		while (colindex > 0 && billy[colindex-1] > key)
		{
			billy[colindex] = billy[colindex - 1];
			colindex--;
		}

		billy[colindex] = key;

		for (int i = 0; i < size(billy); i++) //display the current sort result for each round
		{
			cout << billy[i] << " , ";
		}
		cout << endl;
	}

	//Get ending timepoint
	auto stop = high_resolution_clock::now();

	// Get duration. Substart timepoints to
	// get duration. To cast it to proper unit
	// use duration cast method
	auto duration = duration_cast<microseconds>(stop - start);

	//display the time execution
	cout << "Time taken by insertion sort algorithm : " << duration.count() << " microseconds" << endl;

	return 0;
}