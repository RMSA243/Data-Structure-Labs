#include<iostream>
#include<string>
#include<cstring>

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

	int size;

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


	list()
	{
		tail = new Node();

		head = new Node();

		head->next = tail;

		size = 0;
	}

	list(const list& obj)
	{
		this->tail = head = NULL;

		type d;

		this->tail = new Node(d, NULL);

		this->head = new Node(d, tail);

		size = 0;

		if (obj.head->next != obj.tail)
		{
			Node* tmp;
			for (tmp = obj.head->next; tmp != obj.tail; tmp = tmp->next)
			{
				this->insertAtTail(tmp->data);

				size++;
			}
		}


	}

	list& operator=(const list& obj)
	{
		this->tail = head = NULL;

		type d;

		this->tail = new Node(d, NULL);

		this->head = new Node(d, tail);

		size = 0;

		if (obj.head->next != obj.tail)
		{
			Node* tmp;
			for (tmp = obj.head->next; tmp != obj.tail; tmp = tmp->next)
			{
				this->insertAtTail(tmp->data);

				size++;
			}
		}

		return *this;

	}

	void insertAtHead(type const element)
	{
		head->next = new Node(element, head->next);
		size++;
	}

	void insertAtTail(type const element)
	{

		tail->data = element;

		tail->next = new Node(); /* new dummy tail is created here. */

		tail = tail->next;

		size++;

	}

	void print()
	{
		cout << endl;

		if (head->next != tail)
		{
			for (Node* temp = head->next; temp != tail; temp = temp->next)
			{

				if (temp != head->next)
				{
					cout << "->" << temp->data;
				}
				else
				{
					cout << temp->data;
				}
				

			}

			cout << endl;

		}
		else
		{
			cout << "Sorry, List not present. \n\n";
		}

	}

	void eraseAtHead()
	{
		if (head->next != tail)
		{
			Node* temp = head->next->next;

			delete head->next;

			head->next = temp;
		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}

		size--;
	}

	void eraseAtTail()
	{


		if (head->next != tail)
		{

			Node* temp = head;

			while (temp->next->next != tail && temp->next != NULL)
			{

				temp = temp->next;
			}

			Node* ptr = temp->next;
			delete ptr;
			temp->next = tail;

		}
		else
		{
			cout << "Sorry, No list made. \n\n";
		}

		size--;
	}


	void deleteSubSequence();
	

	bool IsEmpty() /*checking if list is empty*/
	{
		return (head->next == tail);
	}

	~list()
	{
		Node* ptr = head;

		while (!IsEmpty())
		{

			ptr = head->next;

			delete head;

			head = ptr;

		}

		delete head;
		delete tail;
	}

};

template <class type>
void list<type>::deleteSubSequence()
{
	Iterator it, it1, it2;

	it = begin();

	it1 = it;
	++it1;


	it2 = it1;
	if (it1 != end())
		++it2;
	

	while (*it1 != 1 && it2 != end())
	{
		++it;

		++it1;

		++it2;
	}

	while(it2 != end() )
	{

		if (*it2 == 0 && *it1 == 1)
		{
			for (; *it2 != 1 && it2 != end() ;)
			{
				++it2;

				it1.delete_next(it1); /*deletes next node*/

				size--;
			}
			
			if (it2 != end())
			{
				++it2;
			}

			++it1;

			it.delete_next(it); /*deletes next node*/
			
			size--;

		}
		else
		{
			++it;
			++it1;
			++it2;
		}

	}

}

int main()
{
	list<int> li;

	li.insertAtTail(1);
	li.insertAtTail(1);
	li.insertAtTail(0);
	li.insertAtTail(0);
	li.insertAtTail(1);
	li.insertAtTail(0);
	li.insertAtTail(1);

	cout << "input list is: \n";
	li.print();

	li.deleteSubSequence();

	cout << "\nList After removal of sub sequence is: \n\n";
	li.print();

	system("pause");
	return 0;
}