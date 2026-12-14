//third tutorial: learn how to use a bubble sort algo in the array
#include <iostream>
#include <chrono> // get current time library
using namespace std;
using namespace std::chrono;

int main()
{
	int billy[] = { 2, 12071, 16, 77, 40, 51 }; //big o notation (worst) = n * n
	int temp = 0; //temp location
	bool swapresult = false;

	// Get starting timepoint
	auto start = high_resolution_clock::now(); //current start time

	for (int round=1; round <= size(billy); round++) //how many round you need for every sort?
	{
		cout << "Round " << round << " : ";
		for (int colindex = 0; colindex < size(billy) - 1; colindex++) //for checking swapping 
		{
			if (billy[colindex] > billy[colindex + 1]) //e.g. col1 > col2
			{
				temp = billy[colindex]; //swapping happen here
				billy[colindex] = billy[colindex + 1];
				billy[colindex + 1] = temp;
				swapresult = true;
			}
		}
		
		for (int i = 0; i < size(billy); i++) //display the current sort result for each round
		{
			cout << billy[i] << " , ";
		}
		cout << endl;

		if (swapresult == false)
		{
			break;
		}
		swapresult = false;
	}

	//Get ending timepoint
	auto stop = high_resolution_clock::now();

	// Get duration. Substart timepoints to
	// get duration. To cast it to proper unit
	// use duration cast method
	auto duration = duration_cast<microseconds>(stop - start);

	//display the time execution
	cout << "Time taken by bubble sort algorithm : " << duration.count() << " microseconds" << endl;

	return 0;
}