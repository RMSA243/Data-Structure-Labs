#include<iostream>

using namespace std;

template<class T>
class Node
{
public:
	T data;
	Node* left;
	Node* right;

	Node(T d = 0);
};


template<class T>
Node<T>::Node(T d)
{
	data = d;
	left = NULL;
	right = NULL;
}

template<class type>
class BST
{
private:

	Node<type>* root;

public:
	BST()
	{
		root = NULL;
	}

	void Duplicate(Node<type>* curr_tree, Node<type>*& dup_tree)
	{

		if (curr_tree)
		{

			dup_tree = new Node(curr_tree->data);

			Duplicate(curr_tree->left, dup_tree->left);

			Duplicate(curr_tree->right, dup_tree->right);

		}

	}

	BST(const BST& obj)
	{
		Duplicate(obj.root, this.root);

	}

	void insert(type n)
	{
		if (root != NULL)
		{
			Node<type>* parent = root;
			Node<type>* child;

			if (root->data > n)
			{
				child = root->left;
			}
			else
			{
				child = root->right;
			}

			while (child != NULL)
			{
				parent = child;

				if (parent->data > n)
				{
					child = parent->left;
				}
				else
				{
					child = parent->right;
				}

			}

			if (parent->data > n)
			{
				parent->left = new Node<type>(n);
			}
			else
			{
				parent->right = new Node<type>(n);
			}


		}
		else
		{
			root = new Node<type>(n);
		}
	}

	bool find(type value)
	{
		return searchR(root, value);

	}

	bool searchR(Node<type>* node, type d)
	{
		if (node) 
		{
			if (node->data > d)
			{
				searchR(node->left, d);
			}
			else if (node->data < d)
			{
				searchR(node->right, d);
			}
			else
			{ 
				return true;
			
			}
			

		}
		else
		{
			return false;
		}
			

	}

	void insert_recursive(type value)
	{
		insert_recursive(value, root);
	}

	void insert_recursive(type value, Node<type>*& node)
	{
		if (node == NULL)
		{

			node = new Node<type>(value);

		}
		else if (node->data > value)
		{
			insert_recursive(value, node->left);
		}
		else
		{
			insert_recursive(value, node->right);
		}

	}

	bool delete_iterative(type val)
	{
		Node<type>* parent = root;

		Node<type>* child = root;

		while (child && child->data != val)
		{

			parent = child;

			if (parent->data > val)
			{
				child = child->left;
			}
			else if (parent->data < val)
			{
				child = child->right;
			}
		}

		if (child)
		{

			if (child == root)
			{
				deleteNode(root);
			}
			else if (parent->left == child)
			{
				deleteNode(parent->left);
			}
			else
			{
				deleteNode(parent->right);
			}

			return true;
		}
		else
		{
			return false;
		}


	}



	void InOrder(Node<type>* t)

	{

		if (t) {

			InOrder(t->left);

			cout << t->data << " | ";

			InOrder(t->right);

		}

	}

	void display()
	{
		InOrder(this->root);

		cout << endl;
	}

	

	bool delete_recursive(type val)
	{

		return deleteR(val, root);

	}

	bool deleteR(type d, Node<type>*& node)
	{

		if (node)
		{


			if (d > node->data)
			{
				deleteR(d, node->right);
			}
			else if (d < node->data)
			{
				deleteR(d, node->left);
			}
			else
			{
				deleteNode(node);
				return true;
			}
		}
		else
		{
			return false;
		}

	}

	void deleteNode(Node <type>*& node) 
	{

		Node <type>* temp = node;

		if (node->left == NULL) 
		{

			node = node->right;

			delete temp;

		}
		else if (node->right == NULL) 
		{

			node = node->left;

			delete temp;

		}
		else 
		{

			type d = getPredecessor(node->left);

			node->data = d;

			deleteR(d, node->left);

		}

	}

	
	type getPredecessor(Node<type>* n)
	{

		while (n->right != NULL)
		{
			n = n->right;
		}

		return n->data;

	}

	void leafSum(int& sum)
	{
		sum = leafSum(root);
	}


	int leafSum(Node<type>* leaf)
	{
		if (leaf == NULL)
		{
			return 0;
		}
		else if (leaf->left == NULL && leaf->right == NULL)
		{
			return 1;
		}
		else
		{
			return leafSum(leaf->left) + leafSum(leaf->right);
		}

	}

	void Destroy(Node<type>*& node)
	{

		if (node)
		{

			Destroy(node->left);

			Destroy(node->right);

			delete node;

		}

	}


	~BST()
	{
		Destroy(root);
	}
};

int main()
{
	BST<int> tr;

	tr.insert(3);
	tr.insert(2);
	tr.insert(5);

	tr.insert_recursive(7);
	tr.insert_recursive(1);
	tr.insert_recursive(9);

	tr.display();
	cout << endl;

	if (tr.find(5))
	{
		cout << "Element is present in BST. \n\n";
	}
	else
	{
		cout << "Sorry, element not present. \n\n";
	}


	int total_leaf = 0;

	tr.leafSum(total_leaf);

	cout << "Total leaves are: " << total_leaf << endl;


	tr.delete_iterative(7);

	tr.delete_recursive(1);

	cout << "BST after deleting '7' iteratively and '1' recursively : \n\n";

	tr.display();


	system("pause");
	return 0;
}