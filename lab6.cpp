#include "lab6.h"
#include <random>
#include <iostream>

using namespace std;

Task outputNumber(int& shared_buffer) 
{
    co_await StartBarrier{};

    while (true) 
    {
        int val = shared_buffer;

        if (val == 0) 
        {
            cout << "[A] STOP signal received (0). Exiting..." << endl;
            break;
        }

        cout << "[A] Even: " << val << endl;

        co_await ReturnToGenerator{};
    }
}

Task squareNumber(int& shared_buffer) 
{
    co_await StartBarrier{};

    while (true) 
    {
        int val = shared_buffer;

        if (val == -1) 
        {
            cout << "[B] STOP signal received (-1). Exiting..." << endl;
            break;
        }

        cout << "[B] Square: " << (val * val) << endl;

        co_await ReturnToGenerator{};
    }
}

Task generator(Task& taskA, Task& taskB, int& shared_buffer, int count) 
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 256);

    for (int i = 0; i < count; ++i) 
    {
        int val = dist(gen);
        shared_buffer = val;

        co_await Dispatcher{ val, taskA, taskB };
    }
	cout << "Workers stopping" << endl;

    shared_buffer = 0;
    co_await Dispatcher{ 0, taskA, taskB };
    cout << " Worker A stopped." << endl;

    shared_buffer = -1;
    co_await Dispatcher{ -1, taskA, taskB };
    cout << "Worker B stopped."
         << "Generator finished" << endl;
}