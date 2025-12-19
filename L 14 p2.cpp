#include<iostream>
#include<List>
using namespace std;

class UnDirectGraph
{
	int v;
	list<int>* adj;

public:

	UnDirectGraph(int n)
	{
		this->v = n;

		this->adj = new list<int>[n];

	}

	void TakeInput(int n, int w)
	{

		adj[n].push_back(w);

	}

	int minTime()
	{

		int total_time = 0;


		bool matched = true;


		list<int>::iterator ite[4]; /*change value according to num of guests*/

		bool hand_shook[4];  /*change value according to num of guests*/

		for (int in = 0; in < v; in++) /*saving starting iterators for all nodes of the graph*/
		{

			ite[in] = this->adj[in].begin();


			hand_shook[in] = false; /*initiallizing an array to false for all nodes*/

		}

		while (matched)
		{
			matched = false;


			for (int index = 0; index < v; index++)
			{


				for (int index2 = 0; index2 < v; index2++) /*setting hand shakes*/
				{


					if (index != index2)
					{


						if ((*(ite[index]) == index2) && (*(ite[index2]) == index) && hand_shook[index] == false && hand_shook[index2] == false) /*checking hand shakes*/
						{

							hand_shook[index] = true;

							hand_shook[index2] = true;

							ite[index]++;
							ite[index2]++;


							matched = true;

						}



					}


				}
			}


			if (matched == true) /*if hand shake happened than add 3 in total time*/
			{


				total_time += 3;


				for (int i = 0; i < v; i++)
				{

					if (ite[i] != this->adj[i].end()) /*if not done hand shaking with every person*/
					{

						hand_shook[i] = false;

					}

				}

			}


		}

		if (total_time > 0) /*checking consistency of the data*/
		{

			return total_time;


		}
		else
		{

			return -1;

		}

	}
};

int main()
{
	int num_of_guests = 4; /*Don't change this otherwise you have to change to array size values in 'mintime' function*/ 

	UnDirectGraph graph(num_of_guests);

	int guest_num = 0;

	for (int row = 0; row < num_of_guests; row++)
	{
		for (int column = 0; column < num_of_guests - 1; column++)
		{
			do
			{
				cout << "Guest number for row [ " << row << " ] , column [ " << column << " ] : ";
				cin >> guest_num;
				cout << endl;

			} while (guest_num < 0);

			graph.TakeInput(row, guest_num);
		}
	}

	cout << "Minimum time taken is : " << graph.minTime() << endl << endl;


	system("pause");
	return 0;
}
