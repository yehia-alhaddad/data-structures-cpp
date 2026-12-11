//#include <iostream>
//#include "priorityQueue.hpp";
//using namespace std;
//
//void moveNthItem(Queue<int>* queue, int N)
//{
//	int num = queue->dequeuePriority(N);
//	queue->enqueuePriority(num);
//}
//
//void displayQueue(Queue<int> * queue)
//{
//	cout << "Current Queue Numbers as below: " << endl;
//	cout << "{";
//
//	int* items = queue->displayQueue();
//	for (int i = 0; i < queue->getSize() ; i++)
//	{
//		cout << items[i];
//		if (i != queue->getSize() - 1)
//		{
//			cout << " , ";
//		}
//	}
//	cout << "}" << endl;
//}
//int main()
//{
//	int queueNumbers[] = { 5, 11, 34, 67, 44, 55 };
//	int N = -1;
//	int option = 0;
//	int sizeQ = size(queueNumbers);
//	Queue<int>* queue = new Queue<int>("Priority Queue");
//	for (int i = 0; i < sizeQ; i++)
//	{
//		queue->enqueue(queueNumbers[i]);
//	}
//	do
//	{
//		system("cls");
//		displayQueue(queue);
//		cout << "Which item you want to move to the front ? (Item No: 1 - " << size(queueNumbers) << ") : ";
//		cin >> N;
//		moveNthItem(queue, N);
//		cout << endl << "After move: " << endl;
//		displayQueue(queue);
//		cout << "Do you want to move any number to the front? 1 = Yes, -9999 = No: ";
//		cin >> option;
//
//	} while (option != -9999);
//}