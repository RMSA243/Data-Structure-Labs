#include<iostream>

using namespace std;

void Sorting(int arr[], int n);

template<class type>
class list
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

	Node* tail;

public:

	list()
	{
		head = 0;
		tail = 0;
	}

	void insertAtHead(type const element)
	{
		if (head != NULL)
		{
			head = new Node(element, head);
		}
		else
		{
			tail = head = new Node(element, head);
		}

	}

	void insertAtTail(type const element)
	{
		if (tail != NULL)
		{
			tail->next = new Node(element, NULL);

			tail = tail->next;
		}
		else
		{
			tail = head = new Node(element, NULL);
		}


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

		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}

	}
	~list() {}
	void eraseAtTail()
	{


		if (tail != NULL)
		{

			Node* temp = head;

			while (temp->next->next != NULL)
			{
				temp = temp->next;
			}

			delete tail;
			temp->next = NULL;
			tail = temp;

		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}


	}

	list& Union(const list const link_A1,const list link_B)
	{
		list<type> link_A;
		for (Node* temp = link_A1.head; temp != NULL; temp = temp->next) {
			link_A.insertAtTail(temp->data);
		}

		Node* temp = link_B.head;

		for (Node* t = link_A.head; t->next != NULL;t)
		{

			temp = link_B.head;

			bool check = false;

			while (temp != NULL)
			{

				if (t->next != NULL && t->next->data == temp->data)
				{
					Node* a = t->next;

					t->next = t->next->next;

					delete a;

					check = true;

					break;
				}

				temp = temp->next;
			}

			if (!check)
			{
				t = t->next;
			}
		}


		temp = link_B.head;

		while (temp != NULL)
		{

			if (link_A.head->data == temp->data)
			{

				link_A.eraseAtHead();
				break;
			}

			temp = temp->next;
		}

		temp = link_B.head;

		while (temp != NULL)
		{
			if (link_A.head == NULL)
			{
				link_A.tail = NULL;

				link_A.insertAtTail(temp->data);
			}
			else
			{
				link_A.insertAtTail(temp->data);

			}

			temp = temp->next;

			
		}

		return link_A;
	}

	list intersection(list B)
	{
		list<type> C;

		for (Node* t = head; t != 0; t = t->next)
		{
			Node* temp = B.head;

			while (temp != 0)
			{

				if (t->data == temp->data)
				{
					C.insertAtTail(t->data);
					break;
				}


				temp = temp->next;
			}

		}

		return C;

	}

	list Sort() 
	{
		int n;
		list<type> S;

		do
		{
			cout << "Please enter total number of elements to make sorted list: " << endl;
			cin >> n;

		} while (n <=0);
		
		int* nums = new int[n];

		for (int j = 0; j < n; j++) 
		{
			cout << " Enter Element ( " << j+1 << " ) : ";
			cin >> nums[j];
		}

		Sorting(nums, n);

		for (int j = 0; j < n; j++) 
		{
			S.insertAtTail(nums[j]);
		}


		return S;

	}



};

int main()
{
	list<int> list_A;

	list_A.insertAtHead(3);
	list_A.insertAtHead(8);
	list_A.insertAtHead(5);
	list_A.insertAtHead(1);
	list_A.insertAtHead(4);

	list<int> list_B;

	list_B.insertAtHead(9);
	list_B.insertAtHead(3);
	list_B.insertAtHead(7);
	list_B.insertAtHead(2);
	list_B.insertAtHead(10);
	list_B.insertAtHead(5);
	list_B.insertAtHead(8);
	list_B.insertAtHead(1);
	list_B.insertAtHead(6);
	list_B.insertAtHead(4);

	cout << "List A is: \n\n";
	list_A.print();

	cout << "List B is: \n\n";
	list_B.print();


	list<int> list_C;
	list_C = list_C.Union(list_A,list_B);

	cout << "Union of AB. list C is\n\n";
	list_C.print();

	list_C = list_A.intersection(list_B);
	cout << "Intersection of AB. list C is\n\n";
	list_C.print();

	list<int> list_D;
	list_D = list_D.Sort();

	cout << "Sorted list D is: \n\n";
	list_D.print();

	system("pause");
	return 0;
}

void Sorting(int arr[], int size) 
{
	bool check = false;

	for (int i = 1; (i < size) && !check; i++) 
	{
		check = true;

		for (int j = 0; j < size - i; j++) 
		{ 

			if (arr[j + 1] < arr[j]) 
			{

				swap(arr[j + 1], arr[j]);

				check = false;

			}
		}
	}
}