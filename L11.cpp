#include<iostream>
#include<vector>
using namespace std;

template<typename v>
struct HashItem
{
    int key;
    v value;
    HashItem* next;



    HashItem() :next(NULL), key(0)
    {}

};



template<typename v>
class HashMap
{
private:

    vector<HashItem<int>> hashVector;
    int currentElements;


public:
    HashMap()
    {
        currentElements = 0;

        hashVector.resize(10); //setting initial capacity

        for (int i = 0; i < hashVector.capacity(); ++i)
        {
            HashItem<int>* hash = new HashItem<int>;
            hashVector[i].next = hash;
        }


    }

    HashMap(int const capacity)
    {
        currentElements = 0;

        if (capacity < 1)
            cout << "Error..\n";

        else
            hashVector.resize(capacity);

        for (int i = 0; i < hashVector.capacity(); ++i)
        {
            HashItem<int>* hash = new HashItem<int>;
            hashVector[i].next = hash;
        }
    }

    void insert(int const key, int const value)
    {

        int index = key % hashVector.size();

        HashItem<int>* temp = new HashItem<int>;


        temp->key = key;
        temp->value = value;


        HashItem<int>* temp2 = hashVector[index].next;

        while (temp2->next)
        {
            temp2 = temp2->next;
        }

        temp2->next = temp;

        ++currentElements;
    }

    void displayHash() 
    {

        for (int i = 0; i < hashVector.size(); i++)
        {
            cout << i;

            HashItem<int>* temp = hashVector[i].next->next;

            while (temp)
            {
                if (temp->key != -1)
                    cout << " --> " << temp->value;
                temp = temp->next;
            }

            cout << endl;

        }
    }


    bool deleteKey(int const key)
    {

        int index = key % hashVector.size();


        bool found = 0;

        HashItem<int>* temp = hashVector[index].next->next;

        while (temp && found != 1)
        {


            if (key == temp->key)
            {

                temp->key = -1;
             

                found = 1;
            }


            temp = temp->next;
        }

        return found;
    }

    HashItem<int>* get(int key)
    {

        int index = key % hashVector.size(); /*returns table size*/

        bool found = 0;

        HashItem<int>* temp = hashVector[index].next->next;


        while (temp && found != 1)
        {

            if (key == temp->key)
            {

                found = 1;

                return temp;


            }



            temp = temp->next;
        }


        return NULL; /*if not found*/
    }

    ~HashMap()
    {


        for (int i = 0; i < ( hashVector.size() ); i++)
        {

            HashItem<int>* temp = hashVector[i].next;

            HashItem<int>* temp1;



            while (temp)
            {

                temp1 = temp;

                temp = temp->next;

                delete temp1;

            }

        }

    }


};


int main() {
    HashMap<HashItem<int>> hash;

    hash.insert(1, 1);
    hash.insert(2, 2);
    hash.insert(3, 3);
    hash.insert(4, 4);

    hash.displayHash();

    hash.deleteKey(3);

    hash.displayHash();

    HashItem<int>* p = hash.get(2);

    cout << "Item is: " << p->key << endl;
   
    return 0;
}