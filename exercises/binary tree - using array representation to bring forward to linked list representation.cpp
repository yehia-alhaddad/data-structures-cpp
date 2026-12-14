#include <iostream>

using namespace std;

struct node {
	int data;
	node* left;
	node* right;
};

node* insert(int n); // function prototype for building tree
void inorder(node* root); // function prototype for inorder
void preorder(node* root);
void postorder(node* root);

//int a[] = { 3, 5, 9, 6, 8, 20, 10, '\0', '\0', 9, '\0', '\0', '\0', '\0', '\0', '\0', '\0' }; //there should be at least 17 values here

int a[] = { 1, 2, 3, 4,'\0', 5, 6, '\0', '\0', '\0', '\0', 7, 8, '\0', '\0', '\0', '\0'};

void main() {

	node* root;
	root = insert(0);
	cout << endl << "Inorder Traversal" << endl;
	inorder(root);
	cout << endl << "Preorder Traversal" << endl;
	preorder(root);
	cout << endl << "Postorder Traversal" << endl;
	postorder(root);
	system("PAUSE");
}

node* insert(int n) { //building the tree

	node* temp = NULL;

	if (a[n] != NULL) {
		temp = new node; //dynamic memory allocation
		temp->left = insert(2 * n + 1);
		temp->data = a[n];
		temp->right = insert(2 * n + 2);
	}

	return temp;
}

void inorder(node* root) {

	if (root != NULL) {
		inorder(root->left);
		cout << root->data << " ";
		inorder(root->right);
	}

}

void preorder(node* root) {

	if (root != NULL) {
		cout << root->data << " ";
		preorder(root->left);
		preorder(root->right);
	}

}


void postorder(node* root) {

	if (root != NULL) {
		postorder(root->left);
		postorder(root->right);
		cout << root->data << " ";
	}

}
