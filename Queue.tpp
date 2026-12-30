// by team contributor
// Implementation of Queue<T>. Included from Queue.h - do not compile separately.

template <class T>
Queue<T>::Queue()
{
    front = nullptr;
    rear = nullptr;
    count = 0;
}

template <class T>
Queue<T>::~Queue()
{
    while (!isEmpty()) dequeue();
}

template <class T>
bool Queue<T>::isEmpty() const
{
    return front == nullptr;
}

template <class T>
int Queue<T>::getCount() const
{
    return count;
}

template <class T>
void Queue<T>::enqueue(T item)
{
    Node* n = new Node;
    n->data = item;
    n->next = nullptr;

    if (front == nullptr) front = n;
    else rear->next = n;

    rear = n;
    count++;
}

template <class T>
T Queue<T>::dequeue()
{
    if (isEmpty()) return T();   // nullptr for pointer types

    Node* n = front;
    T result = n->data;

    front = front->next;
    if (front == nullptr) rear = nullptr;

    delete n;
    count--;
    return result;
}

template <class T>
T Queue<T>::peek() const
{
    if (isEmpty()) return T();
    return front->data;
}

template <class T>
void Queue<T>::print() const
{
    Node* p = front;
    while (p != nullptr)
    {
        cout << *(p->data);
        if (p->next != nullptr) cout << " ";
        p = p->next;
    }
}
