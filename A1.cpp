#include<iostream>
#include<string>
#include<cstring>

using namespace std;


class block
{
private:
	int start_byte_ID;
	int total_bytes;

public:
	block()
	{
		start_byte_ID = 0;
		total_bytes = 0;
	}

	block(int s_b_id, int t_b)
	{
		start_byte_ID = s_b_id;
		total_bytes = t_b;
	}

	bool operator==(block b)const
	{
		if (this->start_byte_ID == b.start_byte_ID && this->total_bytes == b.total_bytes)
		{
			return true;
		}

		return false;
	}

	bool operator>(block b)const
	{
		if (this->start_byte_ID > b.start_byte_ID)
		{
			return true;
		}

		return false;
	}

	bool operator<(block b)const
	{
		if (this->start_byte_ID < b.start_byte_ID)
		{
			return true;
		}

		return false;
	}

	int getStart_id()
	{
		return start_byte_ID;
	}

	int getTotal_bytes()
	{
		return total_bytes;
	}

	void setTotal_bytes(int t)
	{
		total_bytes = t;
	}

	void setStart_id(int id)
	{
		start_byte_ID = id;
	}

	friend ostream& operator<<(ostream& o, const block& b);

};

ostream& operator<<(ostream& o, const block& b)
{
	o << "Start id: " << b.start_byte_ID << endl;
	o << "Total bytes: " << b.total_bytes << endl;

	return o;
}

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
		friend class list;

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

		ListIterator& operator++(int)  /*returning post incremented pointer*/
		{
			Node* curr = NULL;

			if (curr_ptr)
			{
				curr = curr_ptr;

				curr_ptr = curr_ptr->next;
			}

			return (curr);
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
			for (tmp = obj.head->next ; tmp != obj.tail; tmp = tmp->next)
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
		if (head->next != tail)
		{
			for (Node* temp = head->next; temp != tail; temp = temp->next)
			{
					cout << temp->data << endl;

			}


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

	void insert_block_back_in_list(block d) /*can be used only for block data type*/
	{

		for (Node* temp = head->next; temp != tail; temp = temp->next)/*inserting block back in memory pool*/
		{

			if (temp->next == tail)
			{
				if (temp->data < d)
				{
					insertAtTail(d);
				}
				else
				{
					insertAtHead(d);
				}
				

				size++;

				break;
			}
			else if (temp->data < d && temp->next->data > d) /*finding specific in between location for a block*/
			{

				if ( ( temp->data.getStart_id() + temp->data.getTotal_bytes() ) == d.getStart_id())
				{
					temp->data.setTotal_bytes(temp->data.getTotal_bytes() + d.getTotal_bytes());
				}
				else if(temp->next->data.getStart_id() == ( d.getStart_id()+d.getTotal_bytes() ) )
				{
					temp->next->data.setStart_id(d.getStart_id() );

					temp->next->data.setTotal_bytes(d.getTotal_bytes() + temp->next->data.getTotal_bytes());

				}
				else
				{
					temp->next = new Node(d, temp->next);

					size++;
				}

				break;
			}
		}
	}

	void remove_element(Iterator t,block b, int req) /*removing memory from pool*/
	{
		if (b.getTotal_bytes() == req)
		{
			t.curr_ptr->data = t.curr_ptr->next->data;

			Node* temp = t.curr_ptr->next;

			t.curr_ptr->next = t.curr_ptr->next->next;

			delete temp;
		}
		else if(b.getTotal_bytes() > req)
		{
			t.curr_ptr->data.setStart_id(b.getStart_id() + req);

			t.curr_ptr->data.setTotal_bytes(b.getTotal_bytes() - req);
		}

	}

	void adding_block_in_program(Iterator t, block b) /*adding block in existing program*/
	{
		t.curr_ptr->data.insert_new_memory(b);
	}

	void deleting_program(Iterator t) /*deleting program of progs list*/
	{
		Node* temp = t.curr_ptr->next;

		t.curr_ptr->data = t.curr_ptr->next->data;

		t.curr_ptr->next = t.curr_ptr->next->next;

		delete temp;
	}

	bool IsEmpty() /*checking if list is empty*/
	{
		return (!head);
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
	}

};


class program
{
private:

	string id;
	int size;
	list<block> storage; /*link list of blocks*/
public:

	program()
	{
		id = "\0";
		size = 0;
	}

	program(string s_id, int s, const list<block> l)
	{
		id = s_id;

		size = s;

		storage = l;
	}

	void set_program(string d, int s, list<block> l)
	{
		id = d;
		size = s;
		storage = l;
	}

	string get_ID()
	{
		return id;
	}

	list<block> get_storage()
	{
		return storage;
	}

	void insert_new_memory(block b) /*inserting new memory block in programs list*/
	{
		storage.insertAtTail(b);

		size += b.getTotal_bytes();
		
	}

	friend ostream& operator<<(ostream& o, const program& p);

};

ostream& operator<<(ostream& o, const program& p)
{
	o << "Program ID is: " << p.id << endl;
	o << "Program size is: " << p.size << endl;

	list<block> st = p.storage;

	o << "Program storage list is: \n" << endl;

	st.print();

	return o;
}

class memoryManagementSystem
{
private:

	list<block> pool;
	list<program> progs;
	int sizeOfMemory;
	bool strategy;

public:
	memoryManagementSystem(int r, bool strat) /*constructor*/
	{
		pool.insertAtTail(block(0, r));

		sizeOfMemory = r;

		strategy = strat;
		
	}

	void addBlockToPool(int st, int r) /*adding main/major block in pool*/
	{
		if ( (++pool.begin() ) == pool.end())
		{
			pool.insertAtTail(block(st, r));
		}
		else if (st == 0)
		{
			do
			{
				pool.eraseAtTail();

			} while ((++pool.begin()) != pool.end());

			pool.insertAtTail(block(st, r));
		}
		else
		{
			cout << "Sorry, incorrect parameters are sent. \n\n";
		}
	}


	bool GetMem(string id, int req)
	{
		list<block>::Iterator ptr;

		bool check = false;

		if (strategy == true) /*Implementing strategy one*/
		{
			ptr = ++pool.begin();

			for (; ptr != pool.end(); ++ptr)
			{
				block b = *ptr;

				if (b.getTotal_bytes() == 0)
				{
					break;
				}

				if (b.getTotal_bytes() >= req) /*checking if required memory space is available or not*/
				{
					check = true;

					pool.remove_element(ptr, b, req); /*removing specific memory from pool*/

					b.setTotal_bytes(req);

					bool present = false;

					for (list<program>::Iterator it = ++progs.begin(); it != progs.end(); ++it)
					{
						program p = *it;


						if (id == p.get_ID() )
						{
							present = true;

							progs.adding_block_in_program(it, b);

							break;
						}
					}

					if (present == false)
					{
						list<block> bl;
						bl.insertAtTail(b);

						program p(id,req,bl);

						progs.insertAtTail(p);
						
					}

					break;
					
				}
			}

			return check;
		}
		else /*implementing strategy best-fit*/
		{
			ptr = ++pool.begin();

			list<block>::Iterator pointer;

			int dif = 100000000;

			for (; ptr != pool.end(); ++ptr)
			{
				block b = *ptr;

				if (b.getTotal_bytes() >= req) /*checking if required memory space is available or not*/
				{
					check = true;

					if (dif > (b.getTotal_bytes() - req ) )
					{
						dif = (b.getTotal_bytes() - req);
						pointer = ptr;
					}

				}
			}

			if (check == true) /*if samllest and available best fit space is found*/
			{
				block b = *pointer;

				pool.remove_element(pointer, b, req); /*removing specific memory from pool*/

				b.setTotal_bytes(req);

				bool present = false;

				for (list<program>::Iterator it = ++progs.begin(); it != progs.end(); ++it)
				{
					program p = *it;


					if (id == p.get_ID())
					{
						present = true;

						progs.adding_block_in_program(it, b);

						break;
					}
				}

				if (present == false)
				{
					list<block> bl;
					bl.insertAtTail(b);

					program p(id, req, bl);

					progs.insertAtTail(p);

				}
			}

			return check;
		}

	}

	bool deleteProgram(string id) /*deleting program*/
	{
		bool check = false;

		int n = 0;

		for (list<program>::Iterator it = ++progs.begin(); it != progs.end(); ++it) /*finding program's location*/
		{
			program p = *it;

		
			n++;
			if (n > 5)
			{
				break;
			}

			if (id == p.get_ID())
			{
				check = true;

				list<block> bl = p.get_storage();

				for (list<block>::Iterator ptr = ++bl.begin(); ptr != bl.end(); ++ptr) /*adjusting memory blocks back to pool*/
				{
					pool.insert_block_back_in_list(*ptr);

					n++;

					if (n >5)
					{
						break;
					}
				}

				progs.deleting_program(it); /*deleting program from progs list*/

				break;
			}
		}



		return check;
	}

	void printMemoryPool()
	{
		cout << "Printing free pool memory . \n\n";

		pool.print();
	}

	void printProgs()
	{
		cout << "Programs list is: \n\n";

		if (++progs.begin() != progs.end() )
		{
			progs.print();
		}
		else
		{
			cout << "Sorry, No program in list.\n\n";
		}

		
	}


};



int main()
{
	

	bool strategy = false;
	bool run = true;
	int RAM = 0;
	int input = 0;

	cout << "Enter True (1) for First Come Strategy && False (0) for Best Fit Strategy" << endl;
	cin >> strategy;
	cout << endl;

	cout << "Enter RAM size" << endl;
	cin >> RAM;

	memoryManagementSystem object(RAM, strategy);
	object.addBlockToPool(0, RAM);

	while (run == true)
	{
		cout << endl;
		cout << "Press 1 to enter a program" << endl;
		cout << "Press 2 to delete a program" << endl;
		cout << "Press 3 to view the Pool (Memory of free blocks)" << endl;
		cout << "Press 4 to view the Programs in Memory" << endl;
		cout << "Press 5 to exit the program" << endl;
		cout << endl;

		cin >> input;

		if (input == 1)
		{
			char* programId = new char[8];
			int memoryRequired = 0;
			cout << "Enter Program ID" << endl;
			cin >> programId;
			cout << "Enter memory required for the program" << endl;
			cin >> memoryRequired;
			if (object.GetMem(programId, memoryRequired))
			{
				cout << "Memory succesfully allocated" << endl;
			}
			else
			{
				cout << "Memory not available" << endl;
			}
		}
		else if (input == 2)
		{
			string programId = new char[8];
			cout << "Enter Program ID which you wish to delete for eg P1" << endl;
			cin >> programId;
			if (object.deleteProgram(programId))
			{
				cout << "Memory succesfully deallocated" << endl;
			}
			else
			{
				cout << "Memory can't be deallocated. Program does not exist" << endl;
			}
		}
		else if (input == 3)
		{
			object.printMemoryPool();
		}
		else if (input == 4)
		{
			object.printProgs();
		}
		else if (input == 5)
		{
			run = false;
			cout << "Program exited." << endl;
		}
		else
		{
			cout << "Invalid Input. Enter again" << endl;
		}
	}


	system("pause");

	return 0;
}