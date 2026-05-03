#include <iostream>
#include <exception>
using namespace std;

template <class T>
class Stack
{
    T* data;
    int size;
    int topIndex;

public:
    Stack(int n)
    {
        size = n;
        data = new T[size];
        topIndex = -1;
    }

    Stack(const Stack& s)
    {
        size = s.size;
        topIndex = s.topIndex;
        data = new T[size];

        for (int i = 0; i <= topIndex; i++)
            data[i] = s.data[i];
    }

    ~Stack()
    {
        delete[] data;
    }

    void push(const T& value)
    {
        if (topIndex >= size - 1)
            throw runtime_error("Stack overflow");

        data[++topIndex] = value;
    }

    T pop()
    {
        if (topIndex < 0)
            throw runtime_error("Stack underflow");

        return data[topIndex--];
    }

    T top() const
    {
        if (topIndex < 0)
            throw runtime_error("Stack is empty");

        return data[topIndex];
    }

    bool empty() const
    {
        return topIndex == -1;
    }

    Stack& operator=(const Stack& s)
    {
        if (this != &s)
        {
            delete[] data;

            size = s.size;
            topIndex = s.topIndex;

            data = new T[size];

            for (int i = 0; i <= topIndex; i++)
                data[i] = s.data[i];
        }
        return *this;
    }

    friend ostream& operator<<(ostream& os, Stack<T>& s)
    {
        for (int i = s.topIndex; i >= 0; i--)
            os << s.data[i] << " ";
        os << endl;
        return os;
    }
};


int main()
{
    try
    {
        cout << "===== INT STACK =====\n";

        Stack<int> s(5);

        s.push(10);
        s.push(20);
        s.push(30);

        cout << "Stack: " << s;

        cout << "Top: " << s.top() << endl;

        cout << "Pop: " << s.pop() << endl;
        cout << "After pop: " << s;

        Stack<int> s2 = s;
        cout << "Copied stack: " << s2;

        s.push(40);
        s.push(50);
        s.push(60); 

    }
    catch (runtime_error& e)
    {
        cout << "runtime error: " << e.what() << endl;
    }

    cout << "\n===== DOUBLE STACK =====\n";

    try
    {
        Stack<double> d(3);

        d.push(1.1);
        d.push(2.2);
        d.push(3.3);

        cout << "Stack: " << d;

        while (!d.empty())
            cout << "Pop: " << d.pop() << endl;
    }
    catch (runtime_error& e)
    {
        cout << "runtime error: " << e.what() << endl;
    }

    return 0;
}