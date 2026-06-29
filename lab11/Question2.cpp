#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

class DynIntQueue
{
private:
    struct QueueNode
    {
        int value;
        QueueNode *next;
        QueueNode(int value1, QueueNode *next1 = nullptr)
        {
            value = value1;
            next = next1;
        }
    };
    QueueNode *front;
    QueueNode *rear;

public:
    DynIntQueue();
    ~DynIntQueue();
    
    // Disable copying to prevent memory errors (Rule of Three)
    DynIntQueue(const DynIntQueue &) = delete;
    DynIntQueue &operator=(const DynIntQueue &) = delete;

    void enqueue(int);
    void dequeue(int &);
    bool isEmpty() const;
    void clear();
};

DynIntQueue::DynIntQueue()
{
    front = nullptr;
    rear = nullptr;
}

DynIntQueue::~DynIntQueue()
{
    clear();
}

void DynIntQueue::enqueue(int num)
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

void DynIntQueue::dequeue(int& num)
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

        // FIX: If the queue is now empty, rear must also be nullptr
        if (front == nullptr)
        {
            rear = nullptr;
        }
    }
}

bool DynIntQueue::isEmpty() const
{
    return front == nullptr;
}

void DynIntQueue::clear()
{
    int value; 
    while (!isEmpty())
        dequeue(value);
}

int main()
{
    DynIntQueue iQueue;

    cout << "Enqueuing 5 squares...\n";
    for (int k = 1; k <= 5; k++)
        iQueue.enqueue(k * k);

    cout << "Dequeuing values: ";
    while (!iQueue.isEmpty())
    {
        int value;
        iQueue.dequeue(value);
        cout << value << " ";
    }
    cout << endl;

    return 0;
}