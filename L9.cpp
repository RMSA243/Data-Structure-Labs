#include<iostream>

using namespace std;

template<class type>
class stack
{
private:

	struct Node
	{
	public:
		type data;
		Node* next;

		Node()
		{
			next = 0;
		}

		Node(type d, Node* ptr = NULL)
		{
			data = d;

			next = ptr;
		}
	};

	Node* head;

	int size;

	int curr_size;

public:

	stack()
	{
		head = 0;

		size = 10;

		curr_size = 0;
	}

	stack(int size)
	{
		head = NULL;

		this->size = size;

		curr_size = 0;
	}

	void insertAtHead(type const element)
	{
		head = new Node(element, head);

		curr_size++;
	}

	void print()
	{
		if (head != 0)
		{
			for (Node* temp = head; temp != NULL; temp = temp->next)
			{
				if (temp != NULL)
				{
					cout << temp->data << endl;
				}

			}


		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}

	}

	void eraseAtHead()
	{
		if (head != 0)
		{
			Node* temp = head->next;

			delete head;

			head = temp;

			curr_size--;
		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}

	}

	bool Push(type val)
	{

		if (curr_size < size)
		{
			insertAtHead(val);

			return true;
		}
		else
		{
			return false;
		}

	}

	bool Pop()
	{
		if (!IsEmpty())
		{
			eraseAtHead();

			return true;
		}
		else
		{
			cout << "Sorry, No list present. \n\n";

			return false;
		}
	}

	bool Top(type& element)
	{
		if (IsEmpty())
		{
			return false;
		}
		else
		{
			element = head->data;

			return true;
		}
	}



	bool IsEmpty() /*checking if list is empty*/
	{
		return (!head);
	}

	bool IsFull()
	{
		return (size == curr_size);
	}


	~stack()
	{
		Node* ptr = head;

		while (!IsEmpty())
		{

			ptr = head->next;

			delete head;

			head = ptr;

		}
	}


};



template<class T>
class Node
{
public:
	T data;
	int height;
	Node* left;
	Node* right;

	Node(T d = 0);
	Node(T d, int h)
	{
		data = d;

		height = h;

	}
};


template<class T>
Node<T>::Node(T d)
{
	data = d;
	height = 0;
	left = NULL;
	right = NULL;
}

template<class type>
class AVL_BST
{
private:

	Node<type>* root;

public:
	AVL_BST()
	{
		root = NULL;
	}

	void Duplicate(Node<type>* curr_tree, Node<type>*& dup_tree)
	{

		if (curr_tree)
		{

			dup_tree = new Node<type>(curr_tree->data, curr_tree->height);

			Duplicate(curr_tree->left, dup_tree->left);

			Duplicate(curr_tree->right, dup_tree->right);

		}

	}

	AVL_BST(const AVL_BST& obj)
	{
		Duplicate(obj.root, this->root);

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
				return searchR(node->left, d);
			}
			else if (node->data < d)
			{
				return searchR(node->right, d);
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


		balance(node);

	}

	void balance(Node<type>*& t)
	{

		if (t == nullptr)
		{
			return;
		}

		if (height(t->left) - height(t->right) > 1)
		{

			if (height(t->left->left) >= height(t->left->right))
			{
				rightRotate(t);
			}
			else
			{
				doubleLeftRightRotation(t);
			}
		}
		else if (height(t->right) - height(t->left) > 1)
		{
			if (height(t->right->right) >= height(t->right->left))
			{
				leftRotate(t);
			}
			else
			{
				doubleRightLeftRotation(t);
			}

		}
		t->height = max(height(t->left), height(t->right)) + 1;

	}

	int max(int n1, int n2)
	{
		if (n1 >= n2)
		{
			return n1;
		}

		return n2;
	}

	int height(Node<type>*& t)
	{

		if (t == NULL)
		{
			return -1;
		}

		if (t->left == NULL && t->right == NULL)
		{
			return 0;
		}
		else if(t->left == NULL)
		{
			return t->right->height + 1;
		}
		else if(t->right == NULL)
		{
			return t->left->height + 1;
		}
		else
		{
			return  max(t->left->height, t->right->height) + 1;
		}

		
	}

	void doubleLeftRightRotation(Node<type>*& X)
	{
		leftRotate(X->left);
		rightRotate(X);
	}

	void doubleRightLeftRotation(Node<type>*& X)
	{
		rightRotate(X->right);
		leftRotate(X);
	}

	void rightRotate(Node<type>*& x)
	{

		Node<type>* orphan = x->left->right;

		Node<type>* y = x->left;

		y->right = x;

		x->left = orphan;

		x->height = height(x); // update nodes'

		y->height = height(y); // height values

		x = y;

	}


	void leftRotate(Node<type>*& x)
	{

		Node<type>* orphan = x->right->left;

		Node<type>* y = x->right;

		y->left = x;

		x->right = orphan;

		x->height = height(x); // update nodes'

		y->height = height(y); // height values

		x = y;

	}

	void InOrder(Node<type>* t)

	{

		if (t)
		{

			InOrder(t->left);

			cout << t->data << " | ";

			InOrder(t->right);

		}

	}

	void print()
	{
		InOrder(this->root);

		cout << endl;
	}

	void Print_Post()
	{
		Post_Order(this->root);

		cout << endl;
	}

	void Post_Order(Node<type>* t)
	{
		if (t)
		{

			Post_Order(t->left);

			Post_Order(t->right);

			cout << t->data << " | ";

			

		}
	}


	void Print_Pre()
	{
		Pre_Order(this->root);

		cout << endl;
	}

	void Pre_Order(Node<type>* t)
	{
		if (t)
		{

			cout << t->data << " | ";


			Pre_Order(t->left);

			Pre_Order(t->right);
		}
	}


	void remove(const int& x, Node<type>*& t)
	{

		if (t == NULL)
		{
			return;
		}

		if (x < t->data)
		{
			remove(x, t->left);
		}
		else if (t->data < x)
		{
			remove(x, t->right);
		}
		else if (t->left != NULL && t->right != NULL) 
		{

			t->data = findMin(t->right);

			remove(t->data, t->right);

		}
		else 
		{

			Node* oldNode = t;

			if (t->left != nullptr)
				t = t->left;
			else 
				t = t->right;

			delete oldNode;

		}

		balance(t); // same as insertion

	}

	type findMin(Node<type>* n)
	{

		while (n->left != NULL)
		{
			n = n->left;
		}

		return n->data;

	}

	type findMax()
	{
		if (this->root == NULL)
		{
			cout << "\n\nSorry no list exists. \n\n";

			return -1;
		}
		return findMax(this->root);
		
	}

	type findMax(Node<type>* node)
	{
		if (node->right == NULL)
		{
			return node->data;
		}
		else
		{
			return findMax(node->right);
		}


	}


	void findMax_2_3()
	{
		if (this->root == NULL)
		{
			cout << "\n\nSorry no list exists. \n\n";
		}

		int num = 0;

		findMax_2_3(this->root, num);

	}

	void findMax_2_3(Node<type>* node, int& count)
	{
		if (node->right == NULL)
		{

			++count;
		}
		else
		{
			findMax_2_3(node->right, count);

			if (count == 1 || count == 2)
			{
				cout << endl;

				++count;

				cout << count << " largest is:  " << node->data << endl;

				
			}
		}


	}

	int balance_factor(Node<type>* t)
	{
		if (t)
		{
			return (height(t->right) - (height(t->left)) );
		}
		else
		{
			return 0;
		}
	}


	bool check_AVL()
	{
		return check_AVL(this->root);
	}

	bool check_AVL(Node<type>* n)
	{
		if (n)
		{

			int BF = 0;

			BF = balance_factor(n);

			if (BF >= -1 && BF <= 1)
			{

				if (check_AVL(n->left))
				{

					return check_AVL(n->right);

				}
				else
				{
					return false;
				}


			}
			else
			{
				return false;
			}
			

			
		}
		else
		{
			return true;
		}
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

	void in_order_I()
	{
		Node<type>* node = root;

		stack<Node<type>* > Stack;

		while (node != NULL || !Stack.IsEmpty())
		{

			while (node != NULL)
			{
				Stack.Push(node);

				node = node->left;
			}

			Stack.Top(node);

			Stack.Pop();

			cout << node->data << " | ";

			node = node->right;


		}

		cout << endl;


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


	~AVL_BST()
	{
		Destroy(root);
	}
};


int main()
{

	AVL_BST<int> obj;

	obj.insert_recursive(15);
	obj.insert_recursive(5);
	obj.insert_recursive(25);
	obj.insert_recursive(7);
	obj.insert_recursive(9);
	obj.insert_recursive(3);


	obj.print();

	cout << endl;

	obj.Print_Pre();
	
	cout << endl;

	obj.Print_Pre();

	cout << endl;


	if (obj.check_AVL())
	{
		cout << "\n\n |Tree is AVL| \n\n ";
	}
	else
	{
		cout << "Sorry, tree is not AVL \n\n";
	}

	cout << "Max of AVL tree is: " << obj.findMax() << endl;

	//obj.findMax_2_3();


	cout << "\n\n AVL tree with iterative in order output: \n\n";

	obj.in_order_I();

	system("pause");
	return 0;
}