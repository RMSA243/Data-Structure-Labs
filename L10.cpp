#include<iostream>
#include<vector>

using namespace std;

template <typename T>
class minHeap 
{
public:

	minHeap()
	{
		currentSize = 0;
		data.resize(15);
		capacity = 16;

		
	}

	minHeap(int capacity) // parameterized constructor
	{
		currentSize = 0;
		this->capacity = capacity;
		data.resize(this->capacity);
		
	}

	bool isEmpty() const
	{
		if (currentSize == 0)
		{
			return true;
		}

		return false;
	}

	const T& getMin() const
	{
		return data[0];
	}

	void insert(const T& x)
	{
		if (currentSize < capacity) 
		{
			

			data[currentSize] = x;

			currentSize++;

			ReheapUp(0, currentSize - 1);
		}
		else
		{
			capacity *= 2;

			data.resize(capacity);

			data[currentSize] = x;

			currentSize++;

			ReheapUp(0, currentSize - 1);
		}
	}

	void deleteMin()
	{
		data[0] = data[currentSize - 1];

		currentSize--;

		heapify(0);

	}

	void secondMin()
	{
		if (data[1] > data[2])
		{

			cout << "Second minimum:" << data[2] << endl;
		}
		else
		{

			cout << "Second minimum:" << data[1] << endl;
		}
		
		cout << endl;
	}

	void thirdMin()
	{
		if (data[1] < data[2])
		{


			cout << "Third minimum:" << data[2] << endl;
		}
		else
		{


			cout << "Third minimum:" << data[1] << endl;
		}
		
		cout << endl;

	}

	void print()
	{
		for (int i = 0; i < currentSize; i++)
		{
			cout << data[i] << " | ";
		}

		cout << endl;
	}

	/*void heapSort()
	{
		for (int i = 0; i < currentSize + 1; i++)
		{


			swap(data[0], data[currentSize - i]);


			heapify(0);

		}
	}*/

	void heapSort()
	{
		int numValues = currentSize;

		int index;
		// Convert array values[ 0 . . numValues-1 ] into a heap. Build Heap
		for (index = ((numValues / 2) - 1); index >= 0; index--)
			heapify(index);

		// Sort the array.
		for (index = numValues - 1; index >= 1; index--)
		{
			
			swap(data[index], data[0]);
			heapify_D(0,index-1);

		}
	}

	void convertToMax()
	{

		for (int i = (currentSize - 2) / 2; i >= 0; --i)
			MaxHeapify(i);
	}

private:

	int currentSize; // Number of data in heap
	vector<T> data; // The heap array
	int capacity; // stores the total capacity of heap

	void heapify(int i)
	{
		int minChild, rightChild, leftChild;

		leftChild = 2 * i + 1;

		rightChild = 2 * i + 2;

		if (leftChild <= (currentSize-1) ) 
		{

			if (leftChild == (currentSize - 1) ) // only one child
				minChild = leftChild;
			else 
			{

				if (data[leftChild] >= data[rightChild])
				{
					minChild = rightChild;
				}
				else
					minChild = leftChild;

			}


			if (data[i] > data[minChild]) 
			{

				sw(i, minChild);

				heapify(minChild);
			}

		}

	}

	void heapify_D(int i,int last)
	{
		int minChild, rightChild, leftChild;

		leftChild = 2 * i + 1;

		rightChild = 2 * i + 2;

		if (leftChild <= (last - 1))
		{

			if (leftChild == (last - 1)) // only one child
				minChild = leftChild;
			else
			{

				if (data[leftChild] >= data[rightChild])
				{
					minChild = rightChild;
				}
				else
					minChild = leftChild;

			}


			if (data[i] > data[minChild])
			{

				sw(i, minChild);

				heapify_D(minChild,last);
			}

		}

	}

	void ReheapUp(int root, int last)
	{
		int parent;

		if (last > root) 
		{
			parent = (last - 1) / 2;

			if (data[parent] > data[last])
			{
				sw(parent, last);

				ReheapUp(root, parent);
			}

		}

	}

	void  MaxHeapify(int i)
	{
		int left = i * 2 + 1;
		int right = i * 2 + 2;
		int large = i;

		if (left < currentSize)
			if (data[left] > data[i])
				large = left;

		if (right < currentSize)
			if (data[right] > data[large])
				large = right;

		if (i != large)
		{
			T temp = data[i];
			data[i] = data[large];
			data[large] = temp;
			MaxHeapify(large);
		}
	}

	void sw(int parent,int last)
	{
		T d = data[parent];

		data[parent] = data[last];

		data[last] = d;
	}

};


int main()
{
	minHeap<int> obj(3);

	obj.insert(10);
	obj.insert(40);
	obj.insert(50);
	obj.insert(5);
	obj.insert(60);
	obj.insert(15);
	obj.insert(20);

	cout << "Min heap is: \n\n";

	obj.print();

	obj.secondMin();

	obj.thirdMin();

	//obj.deleteMin(); /*deleting first minimum*/

	//cout << "Second minimum is: " << obj.getMin() << endl;

	//obj.deleteMin(); /*deleting 2nd minimum*/

	//cout << "Third minimum is: " << obj.getMin() << endl;
	//cout << endl;


	cout << "After heapsort: \n\n";

	obj.heapSort();

	obj.print();

	
	obj.convertToMax(); /*deleting 2nd minimum*/

	cout << "after converting to max is: \n\n";
	
	obj.print();

	cout << endl;



	system("pause");
	return 0;
}