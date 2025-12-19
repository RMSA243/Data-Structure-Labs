#include<iostream>
#include<vector>
#include<list>
using namespace std;


class Graph
{
    int V;

    vector< list<int> > adj;
public:
    Graph(int V)
    {

        this->V = V;
        adj.resize(V);
    }

    void TakeInput(int v, int w)
    {


        adj[v].push_back(w);

    }

    void ExploreFunction(int n)
    {
        vector<bool> visited;

        visited.resize(V, false);

        list<int> queue;

        visited[n] = true;
        queue.push_back(n);

        list<int>::iterator i;

        while (!queue.empty())
        {
            n = queue.front(); // Dequeue a vertex from queue and print it
            cout << n << " ";
            queue.pop_front();


            for (i = adj[n].begin(); i != adj[n].end(); ++i)
            {

                if (!visited[*i])
                {

                    visited[*i] = true;
                    queue.push_back(*i);


                }
            }

        }

    }


    void Print()
    {

        bool* visited = new bool[V];

        for (int i = 0; i < V; i++) 
            visited[i] = false;


        list<int> queue;


        for (int i = 0; i < V; i++) 
        {


            if (!visited[i]) 
            {


                visited[i] = true;

                queue.push_back(i);


                list<int>::iterator ite;


                while ( !queue.empty() ) 
                {

                    i = queue.front();
                    cout << i << " ";
                    queue.pop_front();

                   
                    for (ite = adj[i].begin(); ite != adj[i].end(); ++ite)
                    {


                        if (!visited[*ite])
                        {

                            visited[*ite] = true;


                            queue.push_back(*ite);


                        }

                    }


                }



            }


        }


        delete[] visited;

    }



};

// Driver program to test methods of graph class
int main()
{
    // Create a graph given in the above diagram
    Graph g(4);
    g.TakeInput(0, 1);
    g.TakeInput(0, 2);
    g.TakeInput(1, 2);
    g.TakeInput(2, 0);
    g.TakeInput(2, 3);
    g.TakeInput(3, 3);

    cout << "Following is Breadth First Traversal: [( starting from vertex(2) )] ";
    g.ExploreFunction(2);
    cout << endl;

    cout << "Printing whole tree: " << endl;
    g.Print();
    cout << endl;

    cout << "Following is Breadth First Traversal : [( starting from vertex(1) )] ";
    g.ExploreFunction(1);
    cout << endl;


    cout << "Printing whole tree: " << endl;
    g.Print();
    cout << endl;

    system("pause");
    return 0;
}