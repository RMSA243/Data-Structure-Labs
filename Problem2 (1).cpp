#include<iostream>

using namespace std;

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
			head = new Node(element,head);
		}
		else
		{
			tail = head = new Node(element,head);
		}
		
	}

	void insertAtTail (type const element)
	{
		if (tail != NULL)
		{
			tail->next = new Node(element, NULL);

			tail = tail->next;
		}
		else
		{
			tail = head = new Node(element,tail);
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

	void eraseAtHead ()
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

	void eraseAtTail()
	{
		

		if (tail != NULL)
		{

			Node* temp = head;

			while (temp->next->next != NULL)
			{
				temp= temp->next;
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

	/*list Union(list link_A, list link_B)
	{
		Node* temp = link_B.head;

		for (Node* t = link_A.head; t->next != NULL ; t = t->next)
		{
			temp = link_B.head;

			while (temp != NULL)
			{

				if (t->next != NULL && t->next->data == temp->data)
				{
					Node* a = t->next;

					t->next = t->next->next;

					delete a;
				}

				temp = temp->next;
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
			link_A.insertAtTail(temp->data);

			temp = temp->next;
		}

		

		return link_A;
	}*/

	~list()
	{
		delete head;
		delete tail;
	}



//friend list<type> Union(list<type> link_A, list<type> link_B);

};

//template<class type>
//list<type> Union(list<type> link_A, list<type> link_B)
//{
//	Node* temp = link_B.head;
//
//	while (temp != NULL)
//	{
//		link_A.insertAtTail(temp->data);
//
//		temp = temp->next;
//	}
//
//	return link_A;
//}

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

	list_B.print();

	/*list<int> list_C;

	list_C = list_C.Union(list_A,list_B);

	list_C.print();*/

	system("pause");
	return 0;
}