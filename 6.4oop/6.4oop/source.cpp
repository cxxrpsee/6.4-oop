#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class Array
{
    T* data;
    int size;

public:
    Array(int newSize = 0)
    {
        if (newSize < 0)
            throw invalid_argument("Size cannot be negative");

        size = newSize;
        data = new T[size];

        for (int i = 0; i < size; i++)
            data[i] = T();
    }

    Array(const Array<T>& other)
    {
        size = other.size;
        data = new T[size];

        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    ~Array()
    {
        delete[] data;
    }

    int getSize() const
    {
        return size;
    }

    Array<T>& sort()
    {
        for (int i = 0; i < size - 1; i++)
            for (int j = i + 1; j < size; j++)
                if (data[i] > data[j])
                {
                    T temp = data[i];
                    data[i] = data[j];
                    data[j] = temp;
                }

        return *this;
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        return data[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        return data[index];
    }

    Array<T>& operator=(const Array<T>& other)
    {
        if (this != &other)
        {
            delete[] data;

            size = other.size;
            data = new T[size];

            for (int i = 0; i < size; i++)
                data[i] = other.data[i];
        }

        return *this;
    }
};

template <class T>
istream& operator>>(istream& is, Array<T>& a)
{
    cout << "Input " << a.getSize() << " elements:" << endl;

    for (int i = 0; i < a.getSize(); i++)
    {
        cout << "data[" << i << "] = ";
        is >> a[i];
    }

    return is;
}

template <class T>
ostream& operator<<(ostream& os, const Array<T>& a)
{
    for (int i = 0; i < a.getSize(); i++)
        os << a[i] << " ";

    os << endl;
    return os;
}

template <class T>
int binarySearch(const Array<T>& a, const T& key)
{
    int left = 0;
    int right = a.getSize() - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (a[mid] == key)
            return mid;

        if (a[mid] > key)
            right = mid - 1;
        else
            left = mid + 1;
    }

    return -1;
}

int main()
{
    try
    {
        cout << "Array<int>" << endl;

        Array<int> a(7);
        cin >> a;

        a.sort();

        cout << "Sorted array: ";
        cout << a;

        int keyInt;
        cout << "Input key to search: ";
        cin >> keyInt;

        int posInt = binarySearch(a, keyInt);

        if (posInt != -1)
            cout << "Element found at index " << posInt << endl;
        else
            cout << "Element not found" << endl;

        cout << endl;

        cout << "Array<double>" << endl;

        Array<double> b(5);
        cin >> b;

        b.sort();

        cout << "Sorted array: ";
        cout << b;

        double keyDouble;
        cout << "Input key to search: ";
        cin >> keyDouble;

        int posDouble = binarySearch(b, keyDouble);

        if (posDouble != -1)
            cout << "Element found at index " << posDouble << endl;
        else
            cout << "Element not found" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}