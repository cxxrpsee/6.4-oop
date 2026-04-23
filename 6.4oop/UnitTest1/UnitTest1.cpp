#define UNIT_TEST

#include <iostream>
#include <cassert>
#include "../6.4oop/source.cpp"

using namespace std;


void testBinarySearch()
{
    Array<int> a(5);

    a[0] = 2;
    a[1] = 4;
    a[2] = 6;
    a[3] = 8;
    a[4] = 10;

    assert(binarySearch(a, 2) == 0);
    assert(binarySearch(a, 6) == 2);
    assert(binarySearch(a, 10) == 4);
    assert(binarySearch(a, 5) == -1);

    cout << "All binarySearch tests passed!" << endl;
}

int main()
{
    testBinarySearch();
    return 0;
}