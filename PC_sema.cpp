
#include <iostream>
#include <thread>
#include <semaphore>
using namespace std;

int buffer = 0;

binary_semaphore sem(1);

// Producer function
void producer()
{
    sem.acquire();

    buffer = 100;
    cout << "Producer produced: " << buffer << endl;

    sem.release();
}

// Consumer function
void consumer()
{
    sem.acquire();

    cout << "Consumer consumed: " << buffer << endl;

    buffer = 0;

    sem.release();
}

int main()
{
    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
