#include<iostream>
#include<string>
using namespace std;

void print01(string str, int n, int i, string sub);
void print01(int k);


int main()
{
	int k = 0;

	do
	{
		cout << "Please enter a value k : ";
		cin >> k;
		cout << endl;


	} while (k <= 0);

	print01(k);

	system("pause");
	return 0;
}



void print01(string str, int n, int i, string sub)
{
	if (i == n)
	{
		if (sub.length() == n / 2)
			cout << sub << endl;

	}
	else
	{

		print01(str, n, i + 1, sub + str[i]);
		print01(str, n, i + 1, sub);
	}


}


void print01(int k)
{
	string str = "";

	for (int i = 1; i <= k; i++)
	{
		str += "01";

	}


	print01(str, str.length(), 0, "");
}