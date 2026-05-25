#include <iostream>
#include <climits>
#include<queue>
using namespace std;

// Node structure for adjacency list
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

// QueueNode for min-heap (priority queue)
class QueueNode {
public:
    char vertex;
    int distance;
    QueueNode(char v, int d) {
        vertex = v;
        distance = d;
    }
};

// Priority Queue (Min-Heap)
class PriorityQueue {
    QueueNode* arr[100];
    int size;

public:
    PriorityQueue() : size(0) {}

    bool empty() {
        return size == 0;
    }

    void push(int dist, char vertex) {
        QueueNode* newNode = new QueueNode(vertex, dist);
        arr[size++] = newNode;
        heapifyUp(size - 1); // Maintain heap property after insertion
    }

    int pop() {
        if (empty()) return -1;

        // Pop the minimum element
        QueueNode* minNode = arr[0];
        arr[0] = arr[--size]; // Replace root with last element
        heapifyDown(0); // Maintain heap property after removal
        return minNode->vertex-'a';
    }

private:
    void heapifyUp(int idx) {
        while (idx > 0 && arr[idx]->distance < arr[(idx - 1) / 2]->distance) {
            swap(arr[idx], arr[(idx - 1) / 2]);
            idx = (idx - 1) / 2;
        }
    }

    void heapifyDown(int idx) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < size && arr[left]->distance < arr[smallest]->distance) {
            smallest = left;
        }

        if (right < size && arr[right]->distance < arr[smallest]->distance) {
            smallest = right;
        }

        if (smallest != idx) {
            swap(arr[idx], arr[smallest]);
            heapifyDown(smallest);
        }
    }
};

// Graph class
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


    bool printBfs(char s){
        int sIdx=s-'a';
        bool isvisited[10]={false};
        queue<char>q1;
        q1.push(arr[sIdx]->b);
        while(!q1.empty()){
            int start=q1.front()-'a';
            q1.pop();
            if(isvisited[start]==true){
                continue;
            }
            Node*current=arr[start];
            if(current->b==s){
                return true;
            }
            while(current){
                if(isvisited[current->b-'a']==false){
                    q1.push(current->b);
                }
                current=current->next;
            }
        }
    }








};

int main() {
    Graph g1;
    g1.Join('a', 'b', 4);
    g1.Join('a', 'c', 2);
    g1.Join('b', 'c', 5);
    g1.Join('b', 'd', 10);
    g1.Join('c', 'd', 3);
    g1.Join('d', 'e', 7);
    g1.Join('c', 'e', 8);

    g1.print();
    cout << "\nDijkstra's Algorithm:\n";
    g1.dijkstra('a');

    return 0;
}
