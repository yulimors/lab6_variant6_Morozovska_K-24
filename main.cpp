#include <iostream>
#include "lab6.h"

using namespace std;

Task outputNumber(int& shared_buffer);
Task squareNumber(int& shared_buffer);
Task generator(Task& taskA, Task& taskB, int& shared_buffer, int count);

int main() 
{
    int shared_data = 0;

    Task tA = outputNumber(shared_data);
    Task tB = squareNumber(shared_data);

    if (tA.handle) tA.handle.resume();
    if (tB.handle) tB.handle.resume();

    Task gen = generator(tA, tB, shared_data, 10);

    if (gen.handle) 
    {
        gen.handle.resume();
    }

    cout << "All tasks finished" << endl;
    return 0;
}