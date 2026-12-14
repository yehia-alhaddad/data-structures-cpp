//#include<iostream>
//#include "stackArray.hpp"
//
//using namespace std;
//
//int main()
//{
//	string equation = "";
//	char value;
//	cout << "What is your equation? " << endl;
//	cin >> equation;
//
//	Stack<char>* stack1 = new Stack<char>(equation, 10);
//
//	for (int i = 0; i < equation.length(); i++)
//	{
//		if (equation[i] == '(' || equation[i] == '{' || equation[i] == '[')
//		{
//			stack1->Push(equation[i]);
//		}
//		else if (equation[i] == ')' || equation[i] == '}' || equation[i] == ']')
//		{
//			if (!stack1->isEmpty())
//			{
//				value = stack1->Pop();
//				if (equation[i] == ')' && value != '(')
//				{
//					cout << "Left parentheses of ( is missing from the equation of " << stack1->getStackName() << " !" << endl;
//					exit(1);
//				}
//				else if (equation[i] == '}' && value != '{')
//				{
//					cout << "Left parentheses of { is missing from the equation of " << stack1->getStackName() << " !" << endl;
//					exit(1);
//				}
//				else if (equation[i] == ']' && value != '[')
//				{
//					cout << "Left parentheses of [ is missing from the equation of " << stack1->getStackName() << " !" << endl;
//					exit(1);
//				}
//			}
//			else
//			{
//				cout << "Left parentheses is less than the right parentheses in this equation of " << stack1->getStackName() << " !" << endl;
//				exit(1);
//			}
//
//		}
//	}
//
//	if (!stack1->isEmpty())
//	{
//		cout << "Right parentheses is less than the left parentheses in this equation of " << stack1->getStackName() << " !" << endl;
//		exit(1);
//	}
//
//	cout << "The equation of " << stack1->getStackName() << " is correct!" << endl;
//	return 0;
//}