#include<iostream>
#include<string>

using namespace std;

template<class type>
class DLLlist   /*Doubly link list class, it contained many extra useable funtions which can be used for adding new features in the program*/
{
private:
	friend class index;

	friend class DataBase;

	struct Node
	{
	public:
		type data;
		Node* next;
		Node* prev;

		Node()
		{
			next = 0;
		}

		Node(type d, Node* pevptr = NULL, Node* ptr = NULL)
		{
			data = d;

			prev = pevptr;

			next = ptr;
		}
	};

	class ListIterator
	{

	public:


		ListIterator()
		{
			curr_ptr = NULL;
		}

		ListIterator(Node* ptr)
		{
			curr_ptr = ptr;
		}

		ListIterator& operator++() /*returning pre incremented pointer*/
		{
			if (curr_ptr)
				curr_ptr = curr_ptr->next;

			return (*this);
		}

		ListIterator operator++(int)  /*returning post incremented pointer*/
		{
			Node* curr = NULL;

			if (curr_ptr)
			{
				curr = curr_ptr;

				curr_ptr = curr_ptr->next;
			}

			return (ListIterator(curr));
		}

		type& operator*()
		{
			return curr_ptr->data;
		}

		bool operator==(const ListIterator& l)const
		{
			return curr_ptr == l.curr_ptr;
		}

		bool operator!=(const ListIterator& l)const
		{
			return !(curr_ptr == l.curr_ptr);
		}

		void delete_next(const ListIterator& l)
		{
			Node* ptr = l.curr_ptr->next;

			l.curr_ptr->next = l.curr_ptr->next->next;

			delete ptr;
		}

	private:

		Node* curr_ptr;

	};

	Node* head;

	Node* tail;

public:

	typedef ListIterator Iterator;

	Iterator begin() /*location of dummy head*/
	{
		Iterator I(head);

		return I;
	}

	Iterator end() /*location of dummy tail*/
	{
		Iterator I(tail);

		return I;
	}

	DLLlist()
	{
		head = 0;
		tail = 0;
	}

	DLLlist(const DLLlist& obj)
	{
		this->tail = head = NULL;

		if (obj.head != NULL)
		{
			Node* tmp;
			for (tmp = obj.head; tmp != 0; tmp = tmp->next)
			{
				this->insertAtTail(tmp->data);
			}
		}


	}

	void operator=(const DLLlist& obj)
	{
		if (this->head != NULL)
		{
			this->~DLLlist();
		}

		this->tail = head = NULL;

		if (obj.head != NULL)
		{
			Node* tmp;
			for (tmp = obj.head; tmp != 0; tmp = tmp->next)
			{
				this->insertAtTail(tmp->data);
			}
		}

	}

	void insertAtHead(type const element)
	{
		if (head != NULL)
		{
			head = new Node(element, NULL, head);
		}
		else
		{
			tail = head = new Node(element, head, head);
		}

	}

	void insertAtTail(type const element)
	{
		if (tail != NULL)
		{
			tail->next = new Node(element, tail, NULL);

			tail = tail->next;
		}
		else
		{
			tail = head = new Node(element, tail, tail);
		}


	}

	void DeleteFromHead()
	{
		if (head != 0 && head->next != NULL)
		{
			Node* temp = head->next;

			delete head;

			head = temp;

			head->prev = NULL;


		}
		else if (head != 0 && head->next == NULL)
		{
			delete head;

			head = NULL;
			tail = NULL;
		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}

	}

	Node* get_tail()
	{
		return tail;
	}

	void DeleteFromTail()
	{


		if (tail != NULL && tail->prev != NULL)
		{

			Node* temp = tail->prev;

			delete tail;

			temp->next = NULL;
			tail = temp;

		}
		else if (tail != 0 && tail->prev == NULL)
		{
			delete tail;

			tail = NULL;
			head = NULL;
		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}


	}

	void printForward()
	{
		if (head != 0)
		{
			cout << " | ";

			for (Node* temp = head; temp != NULL; temp = temp->next)
			{
				if (temp != NULL)
				{
					cout << temp->data << " | ";
				}

			}

			cout << endl;
		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}
	}

	void PrintReverse()
	{
		if (tail != 0)
		{
			for (Node* temp = tail; temp != NULL; temp = temp->prev)
			{

				cout << temp->data << endl;

			}


		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}
	}

	int size()
	{
		int c = 0;

		if (head != 0)
		{
			for (Node* temp = head; temp != NULL; temp = temp->next)
			{
				c++;

			}


		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}


		return c;
	}

	type ReturnMiddle()
	{
		int s_m = ((this->size()) / 2) + 1;

		Node* tmp = head;

		for (int i = 1; i <= s_m; i++)
		{
			if (head == NULL)
			{
				return 0;
			}
			else if (i == s_m)
			{
				return tmp->data;
			}

			tmp = tmp->next;
		}

	}

	bool IsEmpty()
	{
		return (!head);
	}

	type FindMax()
	{
		type max;

		if (head != NULL)
		{
			max = head->data;

			for (Node* temp = head; temp != NULL; temp = temp->next)
			{
				if (temp->data > max)
				{
					max = temp->data;
				}

			}

			return max;

		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}


	}

	void InsertAfter(type val, type key)
	{
		type find = val;

		for (Node* temp = head; temp != NULL; temp = temp->next)
		{
			if (temp->next == NULL)
			{
				insertAtTail(key);
			}
			else if (temp->data == find)
			{
				temp->next = temp->next->prev = new Node(key, temp, temp->next);

				break;
			}
		}

		if (head == NULL)
		{
			insertAtTail(key);
		}
	}

	void InsertBefore(type val, type key)
	{
		type find = val;

		for (Node* temp = head; temp != NULL; temp = temp->next)
		{
			if (temp->next == NULL && temp->data != find)
			{
				insertAtTail(key);
			}
			else if (temp->data == find)
			{
				temp->prev = temp->prev->next = new Node(key, temp->prev, temp);

				break;
			}
		}

		if (head == NULL)
		{
			insertAtTail(key);
		}
	}

	void delete_node(Node* n) /*to delete specific node of the list*/
	{
		Node* temp = n;

		if (head == tail)
		{
			head = tail = NULL;
		}
		else if (n == head)
		{
			head = n->next;


			n->next->prev = NULL;
		}
		else if (n == tail)
		{
			n->prev->next = n->next;

			tail = n->prev;
		}
		else
		{
			n->prev->next = n->next;
		}

		delete temp;

	}

	void merge(DLLlist& l)
	{
		if (!l.IsEmpty())
		{
			for (Node* temp = l.head; temp != NULL; temp = temp->next)
			{
				this->insertAtTail(temp->data);
			}
		}
	}

	~DLLlist()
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

/*Book record class is used to hold and display book records*/

class Book_record  /*Book record class and it includes setters and getters, and cin and out operators*/
{
private:

	int ISSN;
	string title;
	DLLlist<string>* L_authors;
	int Ref_books_num;
	int Issuable_books_num;

public:
	Book_record()
	{
		ISSN = -1;

		title = "\0";

		Ref_books_num = -1;

		Issuable_books_num = -1;

		L_authors = new DLLlist<string>();
	}

	Book_record(const Book_record& B)
	{
		this->ISSN = B.ISSN;
		this->title = B.title;

		this->Issuable_books_num = B.Issuable_books_num;

		this->Ref_books_num = B.Ref_books_num;

		L_authors = new DLLlist<string>();
		
		this->L_authors->operator=(*B.L_authors);
		
	}

	Book_record& operator=(const Book_record& B)
	{
		this->ISSN = B.ISSN;
		this->title = B.title;

		this->Issuable_books_num = B.Issuable_books_num;

		this->Ref_books_num = B.Ref_books_num;

		L_authors = new DLLlist<string>();

		this->L_authors->operator=(*B.L_authors);


		return *this;
	}


	void set_title(string tit)
	{
		this->title = tit;
	}

	void set_author_names()
	{
		if (L_authors != NULL)
		{
			delete L_authors;
		}

		L_authors = new DLLlist<string>();

		int n = 0;
		string name;

		do
		{
			cin.ignore();
			cout << "Please enter author name: ";
			
			getline(cin, name);
			cout << endl;

			this->L_authors->insertAtTail(name);

			cout << "if you want to enter another name please enter '1' :";
			cin >> n;
			cout << endl;



		} while (n == 1);
	}

	void set_num_of_ref_books(int n)
	{
		this->Ref_books_num = n;
	}

	void set_num_of_Issuable_books(int n)
	{
		this->Issuable_books_num = n;
	}

	void set_ISSN(int isn)
	{
		this->ISSN = isn;
	}

	int get_ISSN()
	{
		return this->ISSN;
	}

	friend ostream& operator<<(ostream& o, const Book_record& B);

	friend istream& operator>>(istream& in, Book_record& B);

	~Book_record()
	{
		if (L_authors != NULL)
		{
			delete L_authors;
		}
	}

};

istream& operator>>(istream& in, Book_record& B) /*Input funtion for BOOK record*/
{
	cin.ignore();

	cout << "Enter your Book title: ";
	getline(in,B.title);
	cout << endl;

	int n = 0;
	string name;

	do
	{
		cin.ignore();

		cout << "Please enter author name: ";
		
		getline(in,name);
		cout << endl;

		B.L_authors->insertAtTail(name);

		cout << "if you want to enter another name please enter '1' :";
		cin >> n;
		cout << endl;



	} while (n == 1);

	do
	{
		cout << "Enter number of Ref. Books: ";
		in >> B.Ref_books_num;
		cout << endl;

	} while (B.Ref_books_num < 0);

	
	do
	{
		cout << "Enter number of Issuable Books: ";
		in >> B.Issuable_books_num;
		cout << endl;

	} while (B.Issuable_books_num < 0);

	

	return in;

}

ostream& operator<<(ostream& o, const Book_record& B)  /*Output funtion for BOOK record*/
{
	o << "ISSN: " << B.ISSN << endl;
	o << "Title: " << B.title << endl;

	o << "List of authors: "; 
	B.L_authors->printForward();
	o << endl;

	o << "Number of Reference Books: " << B.Ref_books_num << endl;

	o << "Number of Issuable Books: " << B.Issuable_books_num << endl;

	return o;

}


class index /*this is type of data which would be used by AVL tree's node*/
{
private:

	int ISSN;
	DLLlist<Book_record>::Node* loc;



public:
	index()
	{
		ISSN = -1;

		loc = NULL;
	}

	index(int isn, DLLlist<Book_record>::Node* l)
	{
		ISSN = isn;

		loc = l;

		l = NULL;
	}

	index(const index& in)
	{
		this->ISSN = in.ISSN;

		this->loc = in.loc;
	}

	index& operator=(const index& in)
	{
		this->ISSN = in.ISSN;

		this->loc = in.loc;

		return *this;
	}

	bool operator==(const index& in) const
	{
		return (this->ISSN == in.ISSN);
	}

	bool operator>(const index& in) const
	{
		return (this->ISSN > in.ISSN);
	}

	bool operator<(const index& in) const
	{

		return (this->ISSN < in.ISSN);
	}

	void set_ISSN(int isn)
	{
		this->ISSN = isn;

		loc->data.set_ISSN(isn);
	}

	int get_ISSN()
	{
		return ISSN;
	}

	DLLlist<Book_record>::Node* get_Node()
	{
		return loc;
	}

	void set_Node(DLLlist<Book_record>::Node* n)
	{
		loc = n;
	}

	friend ostream& operator<<(ostream& o, const index& B);

};

ostream& operator<<(ostream& o, const index& B) /*output funtion for index class*/
{
	cout << B.loc->data;

	cout << endl;

	return o;
}



template<class T>
class Node  /*Node class for AVL tree*/
{
public:
	index data;
	int height;
	Node* left;
	Node* right;

	Node(T& d);

	Node(T d, int h)
	{
		data = d;

		height = h;

	}
};


template<class T>
Node<T>::Node(T& d) /*Constructor of AVL tree class*/
{
	data = d;
	height = 0;
	left = NULL;
	right = NULL;
}

template<class type>
class AVL_BST /*AVL tree class, also contained extra funtions to enhance program's features in future*/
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
				cout << node->data << endl;

				return true;

			}


		}
		else
		{
			cout << "No record available for this ISSN number. \n\n";

			return false;
		}


	}


	bool Update(type value, index& n)
	{
		return Update(root, value, n);

	}

	bool Update(Node<type>* node, type d,index& n)
	{

		if (node)
		{

			if (node->data > d)
			{
				return Update(node->left, d, n);
			}
			else if (node->data < d)
			{
				return Update(node->right, d, n);
			}
			else
			{
				n = node->data;

				return true;

			}


		}
		else
		{
			cout << "No record available for this ISSN number. \n\n";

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
		else if (t->left == NULL)
		{
			return t->right->height + 1;
		}
		else if (t->right == NULL)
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
		if (root == NULL)
		{
			cout << "Sorry, no record present. \n\n";

			return;
		}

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

	void remove(const type& x, index& in) /*return that index through parameters 'x' is for search and 'in' will be returned*/
	{
		remove(x, root, in);
	}

	void remove(const type& x, Node<type>*& t, index& in) /*return that index through parameters 'in' */
	{

		if (t == NULL)
		{
			return;
		}

		if (x < t->data)
		{
			remove(x, t->left, in);
		}
		else if (t->data < x)
		{
			remove(x, t->right, in);
		}
		else if (t->left != NULL && t->right != NULL)
		{
			in = t->data;

			t->data = findMin(t->right);

			remove(t->data, t->right, in);

		}
		else
		{

			Node<type>* oldNode = t;

			if (in.get_ISSN() == -1)
			{
				in = t->data;
			}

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


	int balance_factor(Node<type>* t)
	{
		if (t)
		{
			return (height(t->right) - (height(t->left)));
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



class DataBase /*main runner class for the Assignment*/
{
private:
	AVL_BST<index> AVL_index;

	DLLlist<Book_record> list;

public:
	void Create_a_book_record() /*1st task*/ /*assigning ISSN number starting from 10*/
	{
		Book_record book;

		cout << "Enter details of the book : \n\n";

		cin >> book;
		cout << endl;

		if (list.tail != NULL)
		{
			int issn = list.tail->data.get_ISSN();

			++issn;

			book.set_ISSN(issn);
		}
		else
		{
			book.set_ISSN(10);
		}
		
		list.insertAtTail(book); /*adding book in DLL list*/

		index in(book.get_ISSN(), list.tail); /*Index holds ISSN number and pointer towards the new record*/

		AVL_index.insert_recursive(in); /*adding index in AVL tree*/
	}

	void Review_a_book_record(int ISSN) /*2nd task*/
	{
		index in(ISSN, NULL);

		AVL_index.find(in);
	}

	void Update_a_book_record(int ISSN) /*3rd task*/
	{
		index in(ISSN, NULL);

		index in2;



		if (AVL_index.Update(in, in2))
		{
			int n = 1;

			do
			{
				cout << "Press 1 (To change title of the book), Press 2 (To change Author names of the book), Press 3 (To change number of reference books available, Press 'Any Number' (to change number of copies) : \n\n";
				cin >> n;
				cout << endl;

				if (n == 1)
				{
					string name;

					cin.ignore();

					cout << "Please enter title of the book. : ";
					getline(cin, name);
					cout << endl;

					in2.get_Node()->data.set_title(name);
				}
				else if(n == 2)
				{
					in2.get_Node()->data.set_author_names();
				}
				else if (n == 3)
				{
					do
					{
						cout << "Please enter new number of reference books available : ";
						cin >> n;
						cout << endl;

					} while (n < 0);

					

					in2.get_Node()->data.set_num_of_ref_books(n);
				}
				else
				{
					do
					{
						cout << "Please enter new number of Issuable copies of a book available : ";
						cin >> n;
						cout << endl;

					} while (n < 0);
					

					in2.get_Node()->data.set_num_of_Issuable_books(n);
				}

				cout << "If you want to change more feilds enter 1 : ";
				cin >> n;
				cout << endl;

			} while (n == 1);

		}
		else
		{
			cout << "No record with this ISSN is found.\n\n";
		}
	}

	void Delete_a_book_record(int ISSN) /*4th task*/
	{
		index in(ISSN, NULL);

		index in2;

		AVL_index.remove(in, in2);

		if (in2.get_ISSN() == -1)
		{
			cout << "Sorry, no record with this ISSN number is present. \n\n";
		}
		else
		{
			list.delete_node(in2.get_Node());
		}

	}

	void output_every_record()  /*these functions are used just to check the states of the list and tree after alteration*/
	{
		list.printForward();

		cout << endl;

		if (AVL_index.check_AVL())
		{
			cout << "tree is AVL. \n\n";
		}
		else
		{
			cout << "Sorry, tree is not AVL. \n\n";
		}
	}

	void output_all_AVL()  /*these functions are used just to check the states of the list and tree after alteration*/
	{
		AVL_index.print();
	}

};



int main()
{
	

	DataBase database;

	int n = 1; /*checker*/

	do
	{
		database.Create_a_book_record();

		cout << endl;

		cout << "if you want to enter more book records please press 1: ";
		cin >> n;
		cout << endl;


	} while (n == 1);


	cout << "You entered these records please mark the ISSN numbers of the respective books.\n\n";
	database.output_every_record();  /*these functions are used just to check the state of the list and tree after alteration*/

	do
	{
		cout << "Please enter ISSN number of the record you want to update: ";
		cin >> n;
		cout << endl;

		database.Update_a_book_record(n);

		cout << "if you want to update another book record please press 1: ";
		cin >> n;
		cout << endl;

	} while (n == 1 );
	

	do
	{
		cout << "Please enter ISSN number of the record you want to review: ";
		cin >> n;
		cout << endl;

		database.Review_a_book_record(n);

		cout << "if you want to review another book record please press 1: ";
		cin >> n;
		cout << endl;


	} while (n == 1);

	cout << "Now Remaining records are: \n\n";  /*these functions are used just to check the states of the list and tree after alteration*/

	database.output_every_record();

	do
	{
		cout << "Please enter ISSN number of the record you want to delete: ";
		cin >> n;
		cout << endl;

		database.Delete_a_book_record(n);

		cout << "if you want to delete another book record please press 1: ";
		cin >> n;
		cout << endl;


	} while (n == 1);


	cout << "Now Remaining records are: \n\n"; /*these functions are used just to check the states of the list and tree*/
	database.output_every_record();

	cout << "Inorder AvL ouput: \n\n"; /*these functions are used just to check the states of the list and tree after alteration*/

	database.output_all_AVL();

	system("pause");
	return 0;
}