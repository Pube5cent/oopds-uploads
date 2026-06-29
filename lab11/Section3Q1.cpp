#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

// Template definition for the dynamic queue
template <class T>
class DynQueue
{
private:
    struct QueueNode
    {
        T value;
        QueueNode *next;
        QueueNode(T value1, QueueNode *next1 = nullptr)
        {
            value = value1;
            next = next1;
        }
    };
    QueueNode *front;
    QueueNode *rear;

public:
    DynQueue()
    {
        front = nullptr;
        rear = nullptr;
    }

    ~DynQueue()
    {
        clear();
    }

    // Disable copy constructor and copy assignment operator
    DynQueue(const DynQueue &) = delete;
    DynQueue &operator=(const DynQueue &) = delete;

    void enqueue(T num)
    {
        if (isEmpty())
        {
            front = new QueueNode(num);
            rear = front;
        }
        else
        {
            rear->next = new QueueNode(num);
            rear = rear->next;
        }
    }

    void dequeue(T &num)
    {
        if (isEmpty())
        {
            cout << "The queue is empty.\n";
            exit(1);
        }
        else
        {
            num = front->value;
            QueueNode* temp = front;
            front = front->next;
            delete temp;

            if (front == nullptr)
            {
                rear = nullptr;
            }
        }
    }

    bool isEmpty() const
    {
        return front == nullptr;
    }

    void clear()
    {
        T dummy;
        while (!isEmpty())
            dequeue(dummy);
    }
};

// Driver Program to demonstrate functionality with multiple data types
int main()
{
    // 1. Testing with Integers
    cout << "--- Testing Integer Queue ---" << endl;
    DynQueue<int> intQueue;
    
    intQueue.enqueue(10);
    intQueue.enqueue(20);
    intQueue.enqueue(30);

    while (!intQueue.isEmpty())
    {
        int val;
        intQueue.dequeue(val);
        cout << "Dequeued: " << val << endl;
    }

    // 2. Testing with Strings
    cout << "\n--- Testing String Queue ---" << endl;
    DynQueue<string> stringQueue;
    
    stringQueue.enqueue("Alice");
    stringQueue.enqueue("Bob");
    stringQueue.enqueue("Charlie");

    while (!stringQueue.isEmpty())
    {
        string name;
        stringQueue.dequeue(name);
        cout << "Dequeued: " << name << endl;
    }

    return 0;
}