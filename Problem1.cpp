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

	~list()
	{
		delete head;
		delete tail;
	}

};

int main()
{
	list<int> object;

	object.insertAtHead(2);
	object.insertAtHead(6);
	object.insertAtHead(7);



	object.insertAtTail(3);
	object.insertAtTail(8);
	object.insertAtTail(1);

	object.eraseAtHead();

	object.eraseAtTail();


	object.print();


	system("pause");
	return 0;
}