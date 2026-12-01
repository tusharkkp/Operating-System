
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <condition_variable>
using namespace std;

int buffer = 0;

mutex m;
condition_variable cv;

counting_semaphore<1> sem(1);

// Producer function
void producer()
{
    sem.acquire();

    m.lock();

    buffer = 100;
    cout << "Producer produced: " << buffer << endl;

    m.unlock();

    sem.release();

    cv.notify_one();
}

// Consumer function
void consumer()
{
    unique_lock<mutex> lock(m);

    cv.wait(lock, [] { return buffer != 0; });

    cout << "Consumer consumed: " << buffer << endl;

    buffer = 0;
}

int main()
{
    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
