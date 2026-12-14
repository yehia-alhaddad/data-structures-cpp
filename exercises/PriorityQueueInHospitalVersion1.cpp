//Exercise 3: Learn how to use the Linked list queue concept 
//to build a priority queue
//assume we are making hospital queue system
#include "PriorityQueue.h";
#include <string>

int main()
{
	string queues[] = { "5", "11", "34", "67", "43", "55" };

	Queue queue1("Counter 1 ");
	//enqueue in FIFO first
	for (int i = 0; i < size(queues); i++)
	{
		queue1.enQueue(queues[i]);
	}

	queue1.displayQueue();
	cout << endl;

	int answer = 0;

	while (answer != -9999)
	{
		cout << "Which item no. you wish to bring to front of list? ";
		cin >> answer;

		queue1.moveNthFront(answer);
		queue1.displayQueue();

		cout << "Do you still want to move any item to the front or not? -9999 = No, others = yes: ";
		cin >> answer;
	}
	return 0;
}