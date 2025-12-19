#include<iostream>
#include<string>

using namespace std;

#include<iostream>

using namespace std;

template<class T>
class CircularQueue
{
private:
	int first;
	int last;
	int MaxSize;
	int CurrentSize;
	T* array;

public:

	CircularQueue()
	{
		first = -1;
		last = -1;
		MaxSize = 5;

		CurrentSize = 0;

		array = new T[MaxSize];
	};

	CircularQueue(int s)
	{
		first = -1;
		last = -1;
		MaxSize = s;

		CurrentSize = 0;

		array = new T[s];
	};

	T front()
	{
		return array[first];
	}

	T rear()
	{
		return array[last];
	}

	void enqueue(T e)
	{
		if (CurrentSize < MaxSize)
		{
			if (Isempty())
			{
				last = -1;
				first = -1;
			}

			last++;

			if (first == -1 && last == 0)
				first = last = 0;

			if (last == MaxSize)
			{
				last = 0;
			}

			array[last] = e;

			CurrentSize++;
		}
		else
		{
			cout << "Sorry, no list present. \n\n";
		}

	}

	T dequeue()
	{
		if (CurrentSize != 0)
		{
			T ele = array[first];

			first++;

			if (first == MaxSize)
			{
				first = 0;
			}

			CurrentSize--;

			return ele;


		}
		else
		{
			cout << "Sorry, no list present. \n\n";
		}
	}

	int size()
	{
		return CurrentSize;
	}

	bool Isfull()
	{
		if (MaxSize == CurrentSize)
		{
			return true;
		}

		return false;

	}

	bool Isempty()
	{
		if (CurrentSize == 0)
		{
			return true;
		}

		return false;

	}

	void print()
	{
		int j = first;

		for (int i = 0; i < CurrentSize; i++)
		{
			cout << "element ( " << j << " ) : " << array[j] << endl;

			if (j == last)
			{
				break;
			}

			j++;

			if (j == MaxSize)
			{
				j = 0;
			}
		}

	}

	~CircularQueue()
	{
		if (array != NULL)
		{
			delete[] array;
		}
	}

};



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

void addlargenumbers();

int main()
{
	CircularQueue<int> Q(5);

	Q.enqueue(1);
	Q.enqueue(3);
	Q.enqueue(5);
	Q.enqueue(7);
	Q.enqueue(9);

	cout << "queue is: \n\n";
	Q.print();

	stack<int> S(5);

	for (int i = 0; i < 5; i++)
	{
		S.Push(Q.dequeue());
	}

	cout << endl;

	cout << "Stack, after copying queue in it,  is: \n\n";

	S.print();

	cout << endl;

	int ele = 0;

	for (int i = 0; i < 5; i++)
	{
		S.Top(ele);

		Q.enqueue(ele);

		S.Pop();
	}

	cout << "Queue, after copying values from stack in it,  is: \n\n";
	Q.print();

	cout << endl;

	addlargenumbers();

	system("pause");
	return 0;
}

void addlargenumbers()
{
	string s1;
	string s2;

	cout << "Please enter a first number: ";
	cin >> s1;
	cout << endl;

	cout << "Please enter a second number: ";
	cin >> s2;
	cout << endl;

	stack<int> Stack1(30);
	stack<int> Stack2(30);
	stack<int> Resultstack(31);

	int n = 0;

	while (s1[n] != '\0')
	{
		int digit = static_cast<int>(s1[n]) - 48;

		Stack1.Push(digit);

		n++;

	}

	n = 0;

	while (s2[n] != '\0')
	{
		int digit = static_cast<int>(s2[n]) - 48;

		Stack2.Push(digit);

		n++;

	}

	int carry = 0;
	int n1 = 0;
	int n2 = 0;

	cout << "Stack 1 is \n\n";
	Stack1.print();

	cout << endl;

	cout << "Stack 2 is \n\n";
	Stack2.print();

	cout << endl;

	while (!Stack1.IsEmpty() || !Stack2.IsEmpty())
	{
		if (!Stack1.IsEmpty())
		{
			Stack1.Top(n1);
			Stack1.Pop();
		}
		else
		{
			n1 = 0;
		}

		if (!Stack2.IsEmpty())
		{
			Stack2.Top(n2);
			Stack2.Pop();
		}
		else
		{
			n2 = 0;
		}

		int extra = 0;

		if ((n1 + n2) != 9 || carry != 1)
		{
			Resultstack.Push(((n1 + n2) % 10) + carry);
		}
		else
		{
			extra = carry;

			Resultstack.Push(0);
		}

		

		carry = ((n1 + n2) / 10) + extra;

	}

	cout << "Resultant stack is: ";

	while (!Resultstack.IsEmpty())
	{
		Resultstack.Top(n1);
		Resultstack.Pop();

		cout << n1;
	}

	cout << endl;
	
}