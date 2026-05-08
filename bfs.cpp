#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

class Graph
{
public:
    int vertices;
    vector<vector<int>> graph;
    vector<bool> visited;

    Graph(int v)
    {
        vertices = v;
        graph.resize(v);
        visited.resize(v, false);
    }

    void addEdge(int a, int b)
    {
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    void resetVisited()
    {
        for(int i = 0; i < vertices; i++)
        {
            visited[i] = false;
        }
    }

    void parallel_bfs(int start)
    {
        resetVisited();

        queue<int> q;
        q.push(start);
        visited[start] = true;

        while(!q.empty())
        {
            int current = q.front();
            q.pop();

            cout << current << " ";

            #pragma omp parallel for
            for(int i = 0; i < graph[current].size(); i++)
            {
                int neighbor = graph[current][i];

                if(!visited[neighbor])
                {
                    #pragma omp critical
                    {
                        if(!visited[neighbor])
                        {
                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
    }
};

int main()
{
    Graph g(5);

    g.addEdge(0,1);
    g.addEdge(0,2);
    g.addEdge(1,3);
    g.addEdge(2,4);

    cout << "Parallel BFS:\n";

    g.parallel_bfs(0);

    return 0;
}