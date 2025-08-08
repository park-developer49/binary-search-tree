/*practice using bst functions*/

#ifndef BST_H
#define BST_H

#include<iostream>
using namespace std;

class BST
{
	private:
		struct treeNode
		{
			int value;
			treeNode* left;
			treeNode* right;
		};
		treeNode* root;

		void copy(treeNode*&, treeNode*);
		void insert(treeNode*&, treeNode*);
		void displayInOrder(treeNode*) const;
		void destroySubTree(treeNode*);

	public:
		BST();			//default constructor
		BST(const BST &tree);	//copy constructor
		~BST();

		void insertNode(int);
		void display();
};

//private functions
/*copy function: copies the data from one tree into a new tree, in the exact order. 
Passes the second tree by reference so that any changes made to it are permanent*/
void BST::copy(treeNode*& newRoot, treeNode* root)
{
    //base case: checks to see if the first tree has been traversed through
    if(!root)
        return;
    
    /*creates a new node, sets it's left and right to null, and sets the value 
    for it equal to the value of the node of the first tree that the copy function is at*/
    treeNode* newNode = NULL;
    newNode = new treeNode;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->value = root->value;

    //inserts the newNode by calling the insert function
    insert(newRoot, newNode);
    //recursively calls copy, traversing through the left children
    if(root->left)
        copy(newRoot, root->left);
    //recursively calls copy, traversing through the right children
    if(root->right)
        copy(newRoot, root->right);
}

/*insert function: adds a node to the tree by checking the value to see where the new 
child should be placed.*/
void BST::insert(treeNode*& r, treeNode* newNode)
{
    treeNode* node;
    //if there is no root, the root becomes the new node 
    if(!r)
        r = newNode;
    //set node to the root to traverse the tree
    else    
        node = r;
    
    //loops through the tree until the right position is found for the new child
    while(node)
    {
        //checks the left nodes
        if(newNode->value < node->value)
        {
            //places the node as the left child
            if(node->left == NULL)
            {
                node->left = newNode;
                return;
            }
            //keep looking for an empty spot
            else
                node = node->left;
        }
        //check the right node
        else
        {
            //places the node as the right child
            if(node->right == NULL)
            {    
                node->right = newNode;
                return;
            }
            //keep looking for an empty spot
            else
                node = node->right;
        }
    }
}

/*displayInOrder function: prints out the contents of the tree using an 
inorder traversal. Uses recursion to go trough the list*/
void BST::displayInOrder(treeNode* node) const
{
    //check if there's anything to print out
    if(node)
    {
        //if there is a left child, pass it to the function to find the smallest value to print first
        if(node->left)
            displayInOrder(node->left);
        cout << node->value << " ";
        //if there is a right child, pass it to the function to print out the larger values after printing the smaller ones
        if(node->right)
            displayInOrder(node->right);
    }
}

/*destroySubTree function: deletes a section of the tree by using the 
specified position of the tree passed as a parameter to the function*/
void BST::destroySubTree(treeNode* node)
{
    //check if there's anything in the tree
    if(node)
    {
        //keep traversing the tree until the bottom most left child is found
        if(node->left)
            destroySubTree(node->left);
        //keep traversing the tree until the bottom most right child is found
        else if(node->right)
            destroySubTree(node->right);
        //delete the node
        delete node;
    }
}

//public functions
/*constructor: initialize root to null, so that a value can be stored in it later*/
BST::BST()
{
    this->root = NULL;
}

/*copy constructor: initialize root for the new tree to 
null, then pass both roots to the copy function*/
BST::BST(const BST &tree)
{
    this->root = NULL;
    copy(this->root, tree.root);
}

/*destructor: passes the root to the destroySubTree 
function, so that it deletes the whole tree*/
BST::~BST()
{
    treeNode* node = this->root;
    destroySubTree(node);
}

/*insertNode function: dynamically creates a new node, sets its right and left 
pointers to null, and sets its value equal to the number passed as a parameter.
Calls the insert function to insert it into the tree*/
void BST::insertNode(int num)
{
    //create the new node and set its values
    treeNode* newNode = NULL;
    newNode = new treeNode;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->value = num;
    
    //call the insert function to add it to the tree
    insert(this->root, newNode);
}

/*display function: calls the private displayInOrder function 
to print out all the node in the tree inorder*/
void BST::display()
{
    displayInOrder(this->root);
}

#endif
