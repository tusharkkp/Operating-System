
#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

int buffer = 0;
mutex m;

// Producer function
void producer()
{
    m.lock();

    buffer = 100;
    cout << "Producer produced: " << buffer << endl;

    m.unlock();
}

// Consumer function
void consumer()
{
    m.lock();

    cout << "Consumer consumed: " << buffer << endl;

    buffer = 0;

    m.unlock();
}

int main()
{
    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
