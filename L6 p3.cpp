#include <iostream>
#include <string>
using namespace std;


int C(int n, int r);


int main() 
{

	int n, r;

	do
	{
		cout << "Please enter a value for 'n' and wiht space 'r' for 'nCr' calculation: ";
		cin >> n >> r;
		cout << endl;

	} while (n <= 0 && r <= 0 && n < r);


	cout << "nCr = " << C(n, r) << endl;


	system("pause");
	return 0;

}


int C(int n, int r)
{
	if (r > n)
		return 0;
	if (r == 0 || r == n)
		return 1;
	else
	{
		return C(n - 1, r - 1) + C(n - 1, r);
	}
}