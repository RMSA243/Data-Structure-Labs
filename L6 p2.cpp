#include <iostream>
#include <string>
using namespace std;

bool sorted(int array[], int n, int i, char c) // character 'c' will tell type of sorting to be checked
{

	if (i == n - 1) 
		return true;
	else if (array[i] > array[i + 1] && c == 'a')
	{
		return false;
	}
	else if (array[i] < array[i + 1] && c != 'a')
	{
		return false;
	}
	else 
	{
		return	sorted(array, n, i + 1, c);
	}

}



int main() 
{

	int array[4] = { 4, 3, 2, 1 };

	int arr[4] = { 3,1,1,3 };

	int ar[4] = { 1,2,3,4 };

	int size = 4;

	if (sorted(ar, size, 0, 'a')) /* 'a' means ascending order*/
	{
		cout << "Array is sorted. \n\n";
	}
	else
	{
		cout << "Sorry, array is not sorted. \n\n";
	}


	system("pause");

	return 0;

}
