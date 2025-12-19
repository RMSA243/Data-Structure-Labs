#include<iostream>
#include<string>
#include<list>
#include<vector>

using namespace std;


void showlist(list<string> li) /*this will output the list*/
{
	list<string>::iterator it;

	for (it = li.begin(); it != li.end(); ++it)
	{
		cout << " | " << *it << " | ";
	}
		
	cout << endl;

}


/*Book record class is used to hold and display book records*/

class Book_record  /*Book record class and it includes setters and getters, and cin and out operators*/
{
private:

	int ISSN;
	string title;
	list<string>* L_authors;
	int Ref_books_num;
	int Issuable_books_num;

public:
	Book_record()
	{
		ISSN = -1;

		title = "\0";

		Ref_books_num = -1;

		Issuable_books_num = -1;

		L_authors = new list<string>();
	}

	Book_record(const Book_record& B)
	{
		this->ISSN = B.ISSN;
		this->title = B.title;

		this->Issuable_books_num = B.Issuable_books_num;

		this->Ref_books_num = B.Ref_books_num;

		L_authors = new list<string>();

		this->L_authors->operator=(*B.L_authors);

	}

	Book_record& operator=(const Book_record& B)
	{
		this->ISSN = B.ISSN;
		this->title = B.title;

		this->Issuable_books_num = B.Issuable_books_num;

		this->Ref_books_num = B.Ref_books_num;

		L_authors = new list<string>();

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

		L_authors = new list<string>();

		int n = 0;
		string name;

		do
		{
			cin.ignore();
			cout << "Please enter author name: ";

			getline(cin, name);
			cout << endl;

			this->L_authors->push_back(name);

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


/*Book record class input function*/
istream& operator>>(istream& in, Book_record& B) /*Input funtion for BOOK record*/
{
	cin.ignore();

	cout << "Enter your Book title: ";
	getline(in, B.title);
	cout << endl;

	int n = 0;
	string name;

	do
	{
		cout << "if there is no input message shown please press enter only once. \n\n";
		cin.ignore();

		cout << "Please enter author name: ";

		getline(in, name);
		cout << endl;

		B.L_authors->push_back(name);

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


/*Book record class Output function*/
ostream& operator<<(ostream& o, const Book_record& B)  /*Output funtion for BOOK record*/
{
	o << "ISSN: " << B.ISSN << endl;
	o << "Title: " << B.title << endl;

	o << "List of authors: ";
	showlist(*B.L_authors);
	o << endl;

	o << "Number of Reference Books: " << B.Ref_books_num << endl;

	o << "Number of Issuable Books: " << B.Issuable_books_num << endl;

	return o;

}


class index /*this is type of data which would be used by Hashtable's HashItem*/
{
private:

	int ISSN;
	Book_record Book;



public:
	index()
	{
		ISSN = -1;

		
	}

	index(int isn,const Book_record b)
	{
		ISSN = isn;

		Book = b;

	}

	index(const index& in)
	{
		this->ISSN = in.ISSN;

		this->Book = in.Book;
	}

	index& operator=(const index& in)
	{
		this->ISSN = in.ISSN;

		this->Book = in.Book;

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

		Book.set_ISSN(isn);
	}

	int get_ISSN()
	{
		return ISSN;
	}

	void change_title()
	{
		string s;

		cout << "if you don't see any input message then please press enter:\n\n";
		cin.ignore();

		cout << "Please enter new title of the book: ";
		getline(cin, s);
		cout << endl;

		Book.set_title(s);
	}

	void change_auther()
	{
		Book.set_author_names();
	}

	void change_ref_books()
	{
		int num;

		do
		{
			cout << "Please enter number of reference books available: ";
			cin >> num;
			cout << endl;

		} while (num < 0);

		Book.set_num_of_ref_books(num);
	}

	void change_Issuable_copies_books()
	{
		int num;

		do
		{
			cout << "Please enter number of Issuable book copies available: ";
			cin >> num;
			cout << endl;

		} while (num < 0);

		Book.set_num_of_Issuable_books(num);
	}

	friend ostream& operator<<(ostream& o, const index& B);

};

/*Index Output funtion */
ostream& operator<<(ostream& o, const index& B) /*output funtion for index class*/
{
	cout << B.Book;

	cout << endl;

	return o;
}

template <class type>
struct HashItem /*used for hash table's list*/
{
	int key;

	type data;

	int status; /* '0' if empty, '1' if deleted, '2' if filled */

	HashItem()
	{
		status = 0;

		key = -1;
	}

	HashItem(int ke, type dat, int status)
	{
		this->key = ke;
		this->data = dat;
		this->status = status;
	}
};

class DataBase /*main runner class for the Assignment*/
{
private:

	vector<  list< HashItem<index> >  > hashtable; /*vector of type 'list'. list of type 'HashItem'. HashItem of type 'index' */

	int table_size;

public:
	DataBase()
	{
		table_size = 17;

		hashtable.resize(table_size); /*creating hash table of size 17 initially*/
	}

	int get_location(int Isn) /*it will return the index of the table by using universal hash funtion*/
	{
		int a = 7;

		int b = 19;

		return ( ( (a*(Isn) + b) % 97) % table_size);
	}

	void Insert(Book_record book) /*insert funtion for book record*/
	{

		int location = get_location(book.get_ISSN());

		index in(book.get_ISSN(),book);

		

		list<HashItem<index>>::iterator it, first_empty_cell;


		bool found = false;

		bool first_deleted_location = false;



		for ( it = hashtable[location].begin() ; it != hashtable[location].end() && !found; it++)
		{
			HashItem<index> h = *it;

			if (h.key == in.get_ISSN() && h.status != 1)
			{
				found = true;
			}

			if (h.status == 1 && !first_deleted_location)
			{
				first_deleted_location = true;

				first_empty_cell = it;
			}

		}

		if (found)
		{
			cout << "Sorry, This ISSN's record is already present. \n\n";
		}
		else if(first_deleted_location) /*This will fill first empty node (having status = 1) of the list coming before tail and after head*/
		{
			HashItem<index> h;

			h.data = in;

			h.key = in.get_ISSN();

			h.status = 2;

			*first_empty_cell = h;

		}
		else /*if there is no empty or deleted data (with statue = 1) between head and tail*/
		{
			HashItem<index> h;

			h.data = in;

			h.key = in.get_ISSN();

			h.status = 2;

			hashtable[location].push_back(h);
		}


	}

	void Create_a_book_record() /*1st task*/ /*assigning ISSN number starting from 10*/
	{
		Book_record book;

		cout << "Enter details of the book : \n\n";

		int ISN;

		do
		{
			cout << "Enter the ISSN number (greater than zero) of the book: ";
			cin >> ISN;
			cout << endl;

		} while (ISN <= 0);
		

		cin >> book;
		cout << endl;

		book.set_ISSN(ISN);

		Insert(book);
	}

	void Review_a_book_record(int ISSN) /*2nd task*/
	{
		
		int loc = get_location(ISSN);

		list<HashItem<index>>::iterator it;


		bool found = false;



		for (it = hashtable[loc].begin(); it != hashtable[loc].end() && !found; it++)
		{

			HashItem<index> h = *it;

			if (h.key == ISSN && h.status != 1)
			{
				found = true;

				cout << h.data << endl;
			}

		}
		
		if (!found)
		{
			cout << "Sorry, no record is found for this ISSN present. \n\n";
		}

	}

	void Update_a_book_record(int ISSN) /*3rd task*/
	{

		int loc = get_location(ISSN);

		list<HashItem<index>>::iterator it;


		bool found = false;



		for (it = hashtable[loc].begin(); it != hashtable[loc].end() && !found; it++)
		{

			HashItem<index> h = *it;

			if (h.key == ISSN && h.status != 1)
			{
				found = true;

				int n;

				do
				{
					cout << "Press 1 (To change title of the book), Press 2 (To change Author names of the book), Press 3 (To change number of reference books available, Press 'Any Number' (to change number of copies) : \n\n";
					cin >> n;
					cout << endl;

					if (n == 1)
					{
						h.data.change_title();
					}
					else if(n == 2)
					{
						h.data.change_auther();
					}
					else if(n == 3)
					{
						h.data.change_ref_books();
					}
					else
					{
						h.data.change_Issuable_copies_books();
					}

					cout << "If you want to change more feilds enter 1 : ";
					cin >> n;
					cout << endl;

				} while (n == 1);

				*it = h;
			}

		}

		if (!found)
		{
			cout << "Sorry, no record with this ISSN is present. \n\n";
		}

	
	}

	void Delete_a_book_record(int ISSN) /*4th task*/
	{
		int loc = get_location(ISSN);

		list<HashItem<index>>::iterator it;


		bool found = false;



		for (it = hashtable[loc].begin(); it != hashtable[loc].end() && !found; it++)
		{

			HashItem<index> h = *it;

			if (h.key == ISSN && h.status != 1)
			{
				found = true;

				h.status = 1; /* '1' means this record is deleted */

				*it = h;
			}

		}

		if (!found)
		{
			cout << "Sorry, no record is found for this ISSN present. \n\n";
		}

	}

	void out_all()/*this will output all data. Just to check data availability and structure*/
	{
		list<HashItem<index>>::iterator it;

		for (int i = 0; i < 17; i++)
		{

			for (it = hashtable[i].begin(); it != hashtable[i].end(); it++)
			{

				HashItem<index> h = *it;

				cout << h.data << endl;
			}
		}
	}

};



int main()
{


	DataBase database;


	int runner;

	do
	{
		cout << "Please, Press 1: (To create new book record), Press 2: (To review any book record), Press 3 (To update any book record), Press 'Any Number' (To delete any book record) : ";
		cin >> runner;
		cout << endl;

		int n = 1; /*checker*/

		if (runner == 1)
		{
			do
			{
				database.Create_a_book_record();

				cout << endl;

				cout << "if you want to enter more book records please press 1: ";
				cin >> n;
				cout << endl;


			} while (n == 1);

		}
		else if(runner == 2)
		{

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

		}
		else if(runner == 3)
		{

			do
			{
				cout << "Please enter ISSN number of the record you want to update: ";
				cin >> n;
				cout << endl;

				database.Update_a_book_record(n);

				cout << "if you want to update another book record please press 1: ";
				cin >> n;
				cout << endl;

			} while (n == 1);

		}
		else
		{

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

		}


		cout << "Please, Press '1' if you want to perform another operation including (creation, Reviewing, updation or deletion of book any record) : ";
		cin >> runner;
		cout << endl;


	} while (runner == 1);



	/*Uncomment 2 lines below if needed*/

	//cout << " \n\n || outputting all records just for reference not part of assignment || \n\n"; /*this is just to check all data*/

	//database.out_all(); /*Just to check*/

	system("pause");
	return 0;
}