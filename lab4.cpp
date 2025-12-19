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
			next = NULL;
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

		ListIterator(Node* ptr = NULL)
		{
			curr_ptr = ptr;
		}

		ListIterator(const ListIterator& obj)
		{
			curr_ptr = obj.curr_ptr;
		}

		ListIterator& operator++()
		{
			if (curr_ptr)
				curr_ptr = curr_ptr->next;

			return (*this);
		}

		ListIterator& operator++(int)
		{
			Node* cur = NULL;

			if (curr_ptr)
			{
				cur = curr_ptr;

				curr_ptr = curr_ptr->next;
			}

			return (curr);
		}

		type& operator*()
		{
			return curr_ptr->data;
		}

		ListIterator& operator = (const ListIterator& obj)
		{
			curr_ptr = obj.curr_ptr;
			return (*this);
		}

		bool operator==(const ListIterator& l) const
		{
			return curr_ptr == l.curr_ptr;
		}

		bool operator!=(const ListIterator& l) const
		{
			return !(curr_ptr == l.curr_ptr);
		}

	private:

		Node* curr_ptr;

	};

	Node* tail;

public:
	typedef ListIterator Iterator;

	Iterator begin()
	{
		Iterator I(tail->next);

		return I;
	}

	Iterator end()
	{
		Iterator I(tail);

		return I;
	}

	list()
	{
		tail = NULL;
	}

	list(const list& l)
	{
		this->tail = NULL;

		if (l.tail != NULL)
		{
			Node* p = l.tail->next;

			for (;; p = p->next)
			{

				this->insertAtTail(p->data);

				if (l.tail->next == p->next)
					break;

			}

		}

	}

	void insertAtTail(const type element)
	{
		if (tail != NULL)
		{
			tail->next = new Node(element, tail->next);

			tail = tail->next;
		}
		else
		{
			tail = head = new Node(element, this);
		}


	}

	void delet(Node* ptr)
	{
		Node* t = tail->next;

		int n = 0;

		for (; t != tail->next && n > 0; t = t->next)
		{
			if (t->next == ptr)
			{
				t->next = ptr->next;

				if (ptr == tail)
				{
					tail = t;
				}

				delete ptr;

				break;
			}

			n++;
		}

	}

	void Remove_even()
	{
		Node* t = NULL;

		int n = 0

			for (t = tail->next; t != tail->next && n > 0; t = t->next)
			{
				if (t->data / 10 == 0)
				{
					if (t->data % 2 == 0)
					{
						this->delet(t);
					}

				}
				else if (t->data / 10 != 0)
				{
					int num1 = t->data / 10;

					int num2 = t->data % 10;

					int sum = num1 + num2;

					if (sum % 2 == 0)
					{
						this->delet(t);
					}

				}


			}
	}

	void Reverselist()
	{
		Iterator itb, ite, prev, prevhead, next;

		ite = end();
		itb = begin();
		prev = end();

		prevhead = itb;

		do
		{
			next.curr_ptr = itb.curr_ptr->next;
			itb.curr_ptr->next = prev.curr_ptr;
			prev = itb;
			itb = next;
		} while (itb != prevhead);


		tail = prevhead.curr_ptr;
	}

	void SameOccourences(const type& val)
	{
		if (!IsEmpty())
		{
			Iterator itb, ite, itb1;
			itb = ite = end();
			bool firstOneIsDeleted = false;
			int c = 0;
			bool f = false, last = false;
			do
			{
				firstOneIsDeleted = false;
				last = false;
				f = false;
				if (itb.curr_ptr->next->data == val)
				{
					if (itb.curr_ptr == tail)
						firstOneIsDeleted = true;
					if (itb.curr_ptr->next == tail)
						last = true;
					itb1 = itb.curr_ptr->next->next;
					delete itb.curr_ptr->next;
					itb.curr_ptr->next = itb1.curr_ptr;
					++c;
					f = true;
					if (last)
						tail = itb.curr_ptr;
				}
				if (!f)
					itb++;

			} while (itb != tail || firstOneIsDeleted);


			for (int i = 0; i < c; i++)
			{

				insertAtTail(val);

			}

		}

	}

	int Size()
	{
		if (IsEmpty())
			return 0;
		else
		{
			Iterator itb, ite;
			itb = ite = end();
			int size = 0;
			do
			{
				++size;
				++itb;
			} while (itb != ite);
			return size;
		}
	}

	void InsertAfter(const type& val, const type& after)
	{
		if (IsEmpty())
		{
			insertAtTail(val);
			return;
		}
		else
		{
			Iterator itb, ite, itb1;
			itb = ite = end();
			bool inserted = false;
			do
			{
				if ((*itb) == after)
				{
					itb.curr_ptr->next = new Node(val, itb.curr_ptr->next);
					if (itb.curr_ptr == tail)
						tail = itb.curr_ptr->next;
					inserted = true;
					return;
				}
				++itb;
			} while (itb != ite);
			if (!inserted)
				insertAtTail(val);
		}
	}


	void InsertBefore(const type& val, const type& before)
	{
		if (IsEmpty())
		{
			insertAtTail(val);
			return;
		}
		else
		{
			Iterator itb, ite, itb1;
			itb = ite = end();
			bool inserted = false;
			do
			{
				if ((itb.curr_ptr->next->data) == before)
				{
					itb.curr_ptr->next = new Node(val, itb.curr_ptr->next);

					inserted = true;
					return;
				}
				++itb;
			} while (itb != ite);
			if (!inserted)
				insertAtTail(val);
		}
	}

	void Sort()
	{
		if (!IsEmpty())
		{
			Iterator itb, itb1, ite;
			itb = ite = begin();
			do
			{
				itb1 = itb;
				do
				{
					if (*itb1 > *itb)
					{
						*itb1 += *itb;
						*itb = *itb1 - *itb;
						*itb1 -= *itb;
					}
					itb1++;
				} while (itb1 != ite);
				itb++;
			} while (itb != ite);

		}
	}

	void DeleteDuplicates()
	{
		Iterator itb, itb1, itb2, ite;

		itb = ite = begin();

		do
		{

			T val = *itb;
			itb1 = itb;
			itb1++;


			while (*itb1 == val)
			{

				bool last = false;

				if (itb1.curr_ptr == tail)
					tail = itb.curr_ptr;

				itb2.curr_ptr = itb1.curr_ptr->next;

				delete itb1.curr_ptr;

				itb.curr_ptr->next = itb2.curr_ptr;
				itb1 = itb;
				itb1++;
			}

			itb++;

		} while (itb != ite);



	}

	~list()
	{

		if (!IsEmpty())
		{
			Iterator itb, ite, itb1;

			ite = end();
			itb = end();


			do
			{

				itb1 = itb;

				itb1++;
				delete (itb.curr_ptr);

				itb = itb1;

			} while (itb != ite);


		}
		
	}

	bool IsEmpty()
	{
		return (tail == 0);
	}


	friend ostream& operator << (ostream& op, list<type>& obj)
	{
		if (!obj.IsEmpty())
		{
			{
				Iterator itb, ite;
				ite = itb = obj.end();
				do
				{
					itb++;
					cout << *itb << '\t';

				} while (itb != ite);
			}
		}
		return op;
	}
};

template <class type>
ostream& operator << (ostream& op, list<type>& obj);