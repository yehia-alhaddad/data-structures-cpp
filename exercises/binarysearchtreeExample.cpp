////learn how to build a dynamic binary search tree to show item in order
//#include <iostream>
//using namespace std;
//
////structure 
//struct treenode
//{
//	int value;
//	treenode* left;
//	treenode* right;
//};
//
////functions:
//treenode* insert(treenode* root, int data) //learn how to insert the node to a binary tree
//{
//	treenode* newnode = new treenode;
//	newnode->value = data;
//	newnode->left = NULL;
//	newnode->right = NULL;
//
//	if (root == NULL)
//		root = newnode;
//	else
//	{
//		//find who is the newnode parent
//		treenode* parent = NULL;
//		treenode* current = root;
//
//		while (current != NULL)
//		{
//			parent = current;
//
//			if (data < current->value)
//			{
//				current = current->left;
//			}
//			else
//			{
//				current = current->right;
//			}
//		}
//
//		if (data < parent->value)
//			parent->left = newnode;
//		else
//			parent->right = newnode;
//	}
//	return root;
//}
//
//void preorder(treenode * root)
//{
//	if (root != NULL)
//	{
//		cout << root->value << " ";
//		preorder(root->left);
//		preorder(root->right);
//	}
//}
//
//void inorder(treenode* root)
//{
//	if (root != NULL)
//	{	
//		inorder(root->left);
//		cout << root->value << " ";
//		inorder(root->right);
//	}
//}
//void postorder(treenode* root)
//{
//	if (root != NULL)
//	{
//		postorder(root->left);
//		postorder(root->right);
//		cout << root->value << " ";
//	}
//}
//
//bool searchNode(treenode* root, int data)
//{
//	if (root == NULL)
//	{
//		return false;
//	}
//	else
//	{
//		if (root->value == data)
//		{
//			return true;
//		}
//		else if (data < root->value)
//		{
//			searchNode(root->left, data);
//		}
//		else
//		{
//			searchNode(root->right, data);
//		}
//	}
//
//}
//
//int maxValue(treenode * root)
//{
//	treenode* current = root;
//
//	while (current->right != NULL)
//	{
//		current = current->right;
//	}
//	return current->value;
//}
//
//int minValue(treenode* root)
//{
//	treenode* current = root;
//
//	while (current->left != NULL)
//	{
//		current = current->left;
//	}
//	return current->value;
//}
//
//int heightOfTree(treenode* root)
//{
//	if (root == NULL)
//		return 0;
//
//	return 1 + max(heightOfTree(root->left), heightOfTree(root->right));
//}
//
//int CountNodes(treenode* root)
//{
//	if (root == NULL)
//		return 0;
//
//	return 1 + CountNodes(root->left) + CountNodes(root->right);
//}
//
//int FinalSuminTree(treenode* root)
//{
//	if (root == NULL)
//		return 0;
//
//	return root->value + FinalSuminTree(root->left) + FinalSuminTree(root->right);
//}
//
//treenode* removeNode(treenode* root, int deleted_data) 
//{
//	treenode* parent = NULL;
//	treenode* current = root;
//
//	if (current == NULL)
//	{
//		cout << "No node in the tree yet! Can't delete!" << endl;
//		return root;
//	}
//
//	//search which number is your tree node that should be deleted and where it located?
//	while (deleted_data != current->value)
//	{
//		parent = current;
//		if (deleted_data < current->value)
//		{
//			current = current->left;
//		}
//		else
//		{
//			current = current->right;
//		}
//		if (current == NULL)
//		{
//			cout << "The value is not exist in the tree!" << endl;
//			return root;
//		}
//	}
//
//	//situation 1: current node do not have any child ( leaf node)
//	if (current->left == NULL && current->right == NULL)
//	{
//		if (parent->left == current)
//		{
//			parent->left = NULL;
//		}
//		else
//		{
//			parent->right = NULL;
//		}
//		delete current;
//	}
//
//	//situation 2: current node have only left child
//	else if (current->left != NULL && current->right == NULL)
//	{
//		if (parent->left == current)
//		{
//			parent->left = current->left;
//		}
//		else
//		{
//			parent->right = current->left;
//		}
//		delete current;
//	}
//
//	//situation 3: current node have only right child
//	else if (current->left == NULL && current->right != NULL)
//	{
//		if (parent->left == current)
//		{
//			parent->left = current->right;
//		}
//		else
//		{
//			parent->right = current->right;
//		}
//		delete current;
//	}
//
//	//situation 4: both children appear in the current node, we choose from the left subtree nodes as replacement 
//	else
//	{
//		treenode* successor = current->left; // refer to the left subtree to get the numbers
//		treenode* parent1 = NULL;
//
//		while (successor->right != NULL) //find max value in the left substree
//		{
//			parent1 = successor;
//			successor = successor->right;
//		}
//
//		current->value = successor->value;
//
//		if (parent1 == NULL) //directly delete the root item
//		{
//			current->left = successor->left;
//		}
//		else
//		{
//			parent1->right = successor->left;
//		}
//		delete successor;
//	}
//	return root;
//}
//
//int main()
//{
//	treenode* root = NULL;
//	int amountOfData;
//	cout << "How many data you would like to insert to the binary search tree? ";
//	cin >> amountOfData;
//	int data = 0;
//
//	for (int i = 1; i <= amountOfData; i++)
//	{
//		cout << endl << "Value " << i << " : ";
//		cin >> data;
//
//		//check whether it is a duplicate number
//		if (searchNode(root, data)){
//			cout << "This value already appearing in tree, so Duplication of key is not allow! Please try again with other value!";
//			cout << endl;
//			i = i - 1;
//		}
//		else{
//			root = insert(root, data);
//		}
//	}
//
//	//display
//	cout << "Preorder : ";
//	preorder(root);
//	cout << endl;
//
//	cout << "Inorder : ";
//	inorder(root);
//	cout << endl;
//
//	cout << "Postorder : ";
//	postorder(root);
//	cout << endl;
//
//	cout << endl << "The max value in this is " << maxValue(root);
//	cout << endl << "The min value in this is " << minValue(root);
//	cout << endl << "The height of this tree is " << heightOfTree(root);
//	cout << endl << "The nodes count in this tree is " << CountNodes(root);
//	cout << endl << "The total sum in this tree is " << FinalSuminTree(root);
//	return 0;
//}
