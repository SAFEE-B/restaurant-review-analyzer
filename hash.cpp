#include <iostream>
#include <climits>  // For INT_MAX (infinity)

using namespace std;

class Node {
public:
    char b;
    int weight;
    Node* next;
    Node(char b, int w = 0) {
        next = nullptr;
        this->b = b;
        this->weight = w;
    }
};

class Graph {
    Node** arr;
    int size = 10;

public:
    Graph() {
        arr = new Node*[size];
        for (int a = 0; a < size; a++) {
            arr[a] = nullptr;
        }
    }

    void Join(char a, char b, int weight = 0) {
        Node*& head = arr[a - 'a'];
        if (head == nullptr) {
            head = new Node(b, weight);  // Create the first node if the list is empty
            return;
        }
        Node* temp = head;
        while (temp->next) {
            temp = temp->next;  // Move to the end of the list
        }
        temp->next = new Node(b, weight);  // Add the new node with weight
    }

    void print() {
        for (int a = 0; a < size; a++) {
            Node* currentPtr = arr[a];
            cout << char(a + 'a') << ": ";
            while (currentPtr) {
                cout << currentPtr->b << "(" << currentPtr->weight << ") ";
                currentPtr = currentPtr->next;
            }
            cout << endl;
        }
    }

    // Priority Queue to manage the nodes and their distances
    class PriorityQueue {
        struct Element {
            int dist;
            char vertex;
            bool operator<(const Element& other) const {
                return dist > other.dist;  // Min-heap based on distance
            }
        };

    public:
        Element heap[10];
        int heapSize = 0;

        void push(int dist, char vertex) {
            int i = heapSize++;
            heap[i].dist = dist;
            heap[i].vertex = vertex;

            // Heapify up
            while (i > 0 && heap[i].dist < heap[(i - 1) / 2].dist) {
                swap(heap[i], heap[(i - 1) / 2]);
                i = (i - 1) / 2;
            }
        }

        Element pop() {
            if (heapSize == 0) return {INT_MAX, 0};

            Element root = heap[0];
            heap[0] = heap[--heapSize];

            // Heapify down
            int i = 0;
            while (2 * i + 1 < heapSize) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int smallest = i;

                if (left < heapSize && heap[left].dist < heap[smallest].dist)
                    smallest = left;
                if (right < heapSize && heap[right].dist < heap[smallest].dist)
                    smallest = right;

                if (smallest == i) break;

                swap(heap[i], heap[smallest]);
                i = smallest;
            }

            return root;
        }

        bool empty() {
            return heapSize == 0;
        }
    };

    // Dijkstra's Algorithm to find the shortest path from a source node
    void dijkstra(char start) {
        int dist[10]; // Distance array to store the shortest distance
        bool visited[10] = {false}; // Visited array
        int parent[10]; // To store the shortest path (previous node)

        // Initialize distances to infinity
        for (int i = 0; i < 10; i++) {
            dist[i] = INT_MAX;
            parent[i] = -1; // No parent initially
        }
        dist[start - 'a'] = 0; // Distance to start node is 0

        PriorityQueue pq;
        pq.push(0, start);  // Push the start node into the priority queue

        while (!pq.empty()) {
            // Pop the node with the smallest distance
            char u = pq.pop().vertex;
            int uIdx = u - 'a';

            if (visited[uIdx]) {
                continue;  // Skip if already visited
            }
            visited[uIdx] = true; // Mark the node as visited

            Node* current = arr[uIdx];
            while (current) {
                char v = current->b;
                int vIdx = v - 'a';
                int weight = current->weight;

                // Relaxation step
                if (dist[uIdx] + weight < dist[vIdx]) {
                    dist[vIdx] = dist[uIdx] + weight;
                    parent[vIdx] = u;  // Set the parent (previous node)

                    // Push the updated node into the priority queue
                    pq.push(dist[vIdx], v);
                }
                current = current->next;  // Move to the next neighbor
            }
        }

        // Output the shortest distances and the paths
        cout << "Shortest distances from " << start << ":\n";
        for (int i = 0; i < size; i++) {
            if (dist[i] == INT_MAX) {
                cout << char(i + 'a') << ": INF\n"; // If no path exists
            } else {
                cout << char(i + 'a') << ": " << dist[i];
                // Print the path
                cout << ", Path: ";
                printPath(parent, i);
                cout << endl;
            }
        }
    }

    // Function to print the path from the source to the current node
    void printPath(int parent[], int j) {
        if (parent[j] == -1) {
            cout << "No path";
            return;
        }
        if (parent[j] == j) {
            cout << char(j + 'a');
            return;
        }
        printPath(parent, parent[j]);
        cout << " -> " << char(j + 'a');
    }
};

int main() {
    Graph g1;
    // Create a graph with weighted edges
    g1.Join('a', 'b', 4);
    g1.Join('a', 'c', 2);
    g1.Join('b', 'c', 5);
    g1.Join('b', 'd', 10);
    g1.Join('c', 'd', 3);
    g1.Join('d', 'e', 7);
    g1.Join('c', 'e', 8);

    g1.print();

    // Dijkstra's Algorithm
    cout << "\nDijkstra's Algorithm:\n";
    g1.dijkstra('a');

    return 0;
}
