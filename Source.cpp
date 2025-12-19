#include <iostream>
using namespace std;

template <class T>

class CLL
{
	struct node
	{
		T data;
		node* next;
		node(T data = 0, node* tn = 0)
		{
			this->data = data;
			next = tn;
		}
	};
	class CLLIterator
	{
	public:
		node* iptr;
		CLLIterator(node* it = 0)
		{
			iptr = it;
		}

		CLLIterator(const CLLIterator& obj)
		{
			iptr = obj.iptr;
		}

		T& operator * ()
		{
			return iptr->data;
		}
		T& operator ++ ()
		{
			iptr = iptr->next;
			return (iptr->data);
		}
		T& operator ++ (int)
		{
			node* temp = iptr;
			iptr = iptr->next;
			return (temp->data);
		}

		CLLIterator& operator = (const CLLIterator& obj)
		{
			iptr = obj.iptr;
			return (*this);
		}

		bool operator == (const CLLIterator& obj)
		{
			return (iptr->data == obj.iptr->data);
		}

		bool operator != (const CLLIterator& obj)
		{
			return (iptr != obj.iptr);
		}


	};
	node* tail;
public:

	typedef CLLIterator Iter;
	CLL(node* tt = 0)
	{
		tail = tt;
	}
	CLL( CLL& obj)
	{
		tail = 0;
		if (obj.tail != 0)
		{
			CLLIterator itb, ite;
			itb = ite = obj.Begin();
			do
			{
				InsertAtTail((*itb));
				++itb;
			} while (itb != ite);
		}

	}


	bool OnlyOne()
	{
		return (tail = tail->next);
	}

	CLLIterator Begin()
	{
		if (!IsEmpty())
		{
			CLLIterator it(tail->next);
			return it;
		}
		else
		{
			CLLIterator it;
			return it;
		}

	}

	void InsertAtTail(T const val)
	{
		if (!IsEmpty())
		{
			tail = tail->next = new node(val, tail->next);
		}
		else
		{
			tail->next = tail = new node(val);
		}

	}

	CLLIterator End()
	{
		CLLIterator it(tail);
		return it;
	}

	bool IsEmpty()
	{
		return (tail == 0);
	}

	friend ostream& operator << (ostream& op, CLL& obj)
	{
		if (!obj.IsEmpty())
		{
			{
				CLLIterator itb, ite;
				ite = itb = obj.End();
				do
				{
					itb++;
					cout << *itb << '\t';

				} while (itb != ite);
			}
		}
		return op;
	}
	void RemoveEvenDigitSumNodes()
	{
		if (!IsEmpty())
		{
			bool isDeleted = false;
			CLLIterator itb, ite, itb1, itb2;
			itb = End();
			ite = End();
			int digitSum = 0;
			do
			{
				digitSum = 0;
				int number = itb.iptr->next->data;
				while (number > 9)
				{
					int temp = number / 10;
					temp *= 10;
					digitSum += number - temp;
					number /= 10;
				}
				digitSum += number;
				isDeleted = false;

				if (digitSum % 2 == 0)
				{
					if (itb.iptr->next == tail)
						tail = itb.iptr;
					itb1.iptr = itb.iptr->next->next;
					delete itb.iptr->next;
					itb.iptr->next = itb1.iptr;
					isDeleted = true;
				}
				if (!isDeleted)
				itb++;

			} while (itb.iptr != tail || isDeleted);

		}
	}

	void ReverseList()
	{
		CLLIterator itb, ite, prev, prevhead, next;
		ite = End();
		itb = Begin();
		prev = End();
		prevhead = itb;
		do
		{
			next.iptr = itb.iptr->next;
			itb.iptr->next = prev.iptr;
			prev = itb;
			itb = next;
		} while (itb != prevhead);
		tail = prevhead.iptr;
	}

	void SameOccourences(const T& val)
	{
		if (!IsEmpty())
		{
			CLLIterator itb, ite, itb1;
			itb = ite = End();
			bool firstOneIsDeleted = false;
			int c = 0;
			bool f = false, last = false;
			do
			{
				firstOneIsDeleted = false;
				last = false;
				f = false;
				if (itb.iptr->next->data == val)
				{
					if (itb.iptr == tail)
						firstOneIsDeleted = true;
					if (itb.iptr->next == tail)
						last = true;
					itb1 = itb.iptr->next->next;
					delete itb.iptr->next;
					itb.iptr->next = itb1.iptr;
					++c;
					f = true;
					if (last)
						tail = itb.iptr;
				}
				if (!f)
					itb++;

			} while (itb != tail || firstOneIsDeleted);
			for (int i = 0; i < c; i++)
			{
				InsertAtTail(val);
			}
		}
	}
	
	int Size()
	{
		if (IsEmpty())
			return 0;
		else
		{
			CLLIterator itb, ite;
			itb = ite = End();
			int size = 0;
			do
			{
				++size;
				++itb;
			} while (itb != ite);
			return size;
		}
	}

	void InsertAfter(const T& val, const T & after)
	{
		if (IsEmpty())
		{
			InsertAtTail(val);
			return;
		}
		else
		{
			CLLIterator itb, ite, itb1;
			itb = ite = End();
			bool inserted = false;
			do
			{
				if ((*itb) == after)
				{
					itb.iptr->next = new node(val, itb.iptr->next);
					if (itb.iptr == tail)
						tail = itb.iptr->next;
					inserted = true;
					return;
				}
				++itb;
			} while (itb != ite);
			if (!inserted)
				InsertAtTail(val);
		}
	}
	void InsertBefore(const T& val, const T& before)
	{
		if (IsEmpty())
		{
			InsertAtTail(val);
			return;
		}
		else
		{
			CLLIterator itb, ite, itb1;
			itb = ite = End();
			bool inserted = false;
			do
			{
				if ((itb.iptr->next->data) == before)
				{
					itb.iptr->next = new node(val, itb.iptr->next);

					inserted = true;
					return;
				}
				++itb;
			} while (itb != ite);
			if (!inserted)
				InsertAtTail(val);
		}
	}
	void Sort()
	{
		if (!IsEmpty())
		{
			CLLIterator itb,itb1, ite;
			itb = ite = Begin();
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
		CLLIterator itb, itb1, itb2, ite;
		itb = ite = Begin();
		do
		{
			T val = *itb;
			itb1 = itb; 
			itb1++;
			while (*itb1 == val)
			{
				bool last = false;
				if (itb1.iptr == tail)
					tail = itb.iptr;
				itb2.iptr = itb1.iptr->next;
				delete itb1.iptr;
				itb.iptr->next = itb2.iptr;
				itb1 = itb;
				itb1++;
			}
			itb++;

		} while (itb != ite);

	}

	~CLL()
	{

		if (!IsEmpty())
		{
			CLLIterator itb, ite, itb1;
			ite = End();
			itb = End();
			do
			{
				itb1 = itb;
				itb1++;
				delete (itb.iptr);
				itb = itb1;
			} while (itb != ite);
		}
	}
};
template <class T>
ostream& operator << (ostream& op, CLL<T>& obj);

int main()
{
	CLL<int> obj;
	obj.InsertAtTail(27);
	obj.InsertAtTail(2);
	obj.InsertAtTail(23);
	obj.InsertAtTail(5);
	obj.InsertAtTail(27);
	obj.InsertAtTail(28);
	obj.InsertAtTail(23);
	obj.InsertAtTail(23);
	obj.InsertAtTail(213);
	obj.InsertAtTail(0);
	obj.InsertAtTail(23);
	obj.InsertAtTail(4);
	obj.InsertAtTail(1);
	obj.InsertAtTail(3);
	obj.InsertAtTail(33);
	obj.InsertAtTail(23);
	obj.InsertAtTail(23);


	cout << "\nThe Circular linked List \n\n"<< obj;

	obj.RemoveEvenDigitSumNodes();
	cout << "\n\n\nAfter removing even digit sum \n\n"<< obj;

	obj.ReverseList();
	cout << "\n\n\nAfter reversing \n\n"<<obj;

	obj.SameOccourences(23);
	cout << "\n\n\nAfter removing duplicate \n\n"<< obj;

	cout << "\n\n\nThe size :\t" << obj.Size();

	CLL<int> obj2;
	cout << "\n\n\nThe size of obj2 :\t" << obj2.Size();


	CLL<int> obj3;
	obj3.InsertAtTail(1);
	cout << "\n\n\nThe size of obj3 :\t" << obj3.Size();

	if (obj.IsEmpty())
		cout << "\n\n the obj is empty\n";
	else
		cout << "\n\n the obj is not empty\n";

	if (obj2.IsEmpty())
		cout << "\n\n the obj2 is empty\n";
	else
		cout << "\n\n the obj2 is not empty\n";

	if (obj3.IsEmpty())
		cout << "\n\n the obj3 is empty\n";
	else
		cout << "\n\n the obj3 is not empty\n";


	//obj.InsertAfter(12, 5);
	//cout << "\n\n12 is inserted after 5\n" << obj;


	//obj.InsertAfter(12, 3);
	//cout << "\n\n12 is inserted after 3\n" << obj;

	//obj.InsertAtTail(10);

	//obj.InsertAfter(12, 10);
	//cout << "\n\n12 is inserted after 10\n" << obj;


	//obj.InsertAfter(12, 100);
	//cout << "\n\n12 is inserted after 100\n" << obj;




	obj.InsertBefore(12, 5);
	cout << "\n\n12 is inserted before 5\n" << obj;


	obj.InsertBefore(12, 3);
	cout << "\n\n12 is inserted aBefore 3\n" << obj;

	obj.InsertAtTail(10);

	obj.InsertBefore(12, 10);
	cout << "\n\n12 is inserted before 10\n" << obj;


	obj.InsertBefore(12, 100);
	cout << "\n\n12 is inserted before 100\n" << obj;
	obj.InsertAtTail(1);

	obj.Sort();

	cout << "\n\n\nAfter sorting\n" << obj;

	obj.DeleteDuplicates();


	cout << "\n\n\n AFter deleting duplictaes\n" << obj;

	CLL<int> obj4(obj);
	cout << "\n\n\n Make new objext 4 by passing obj as apparmeter to its copy sonstructor\n" << obj4;
	cout << '\n' << obj;


	CLL<int> obj5(obj2);
	cout << "\n\n\n Make new objext 5 by passing obj2 as apparmeter to its copy sonstructor\n" << obj5;
	cout << '\n' << obj2;

	CLL<int> obj6(obj3);
	cout << "\n\n\n Make new objext 6 by passing obj3 as apparmeter to its copy sonstructor\n" << obj6;
	cout << '\n' << obj3;



}
