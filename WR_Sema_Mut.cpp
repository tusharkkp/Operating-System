
#include <iostream>
#include <thread>
#include <semaphore>
using namespace std;

int readCount = 0;
int data = 10;

mutex m;
counting_semaphore<1> wrt(1);

// Reader function
void reader(int id)
{
    m.lock();

    readCount++;

    if (readCount == 1)
        wrt.acquire();

    m.unlock();

    cout << "Reader " << id << " reads data: " << data << endl;

    m.lock();

    readCount--;

    if (readCount == 0)
        wrt.release();

    m.unlock();
}

// Writer function
void writer(int id)
{
    wrt.acquire();

    data++;

    cout << "Writer " << id << " writes data: " << data << endl;

    wrt.release();
}

int main()
{
    thread r1(reader, 1);
    thread r2(reader, 2);
    thread w1(writer, 1);

    r1.join();
    r2.join();
    w1.join();

    return 0;
}
