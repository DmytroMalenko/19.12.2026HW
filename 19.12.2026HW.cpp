#include <iostream>
#include <utility>
#include "UniquePtr.h"

using namespace std;

struct Connection {
    Connection() { cout << "Connection to DB is open\n"; }
    ~Connection() { cout << "Connection is closed\n"; }
    void send(int query) {
        if (query < 0) {
            cout << "Unexpected error!\n";
            return;
        }
        cout << "Query " << query << " complete!\n";
    }
};

int main() {
    MyUniquePtr<Connection> p(new Connection());
    p->send(10);

    MyUniquePtr<Connection> p2 = std::move(p);

    if (!p) {
        cout << "p is empty after move\n";
    }

    p2->send(20);

    MyUniquePtr<int> num(new int(100));
    cout << "Value: " << *num << endl;
    *num += 50;
    cout << "Updated value: " << *num << endl;

    int* raw = num.release();
    cout << "After release, num is empty: " << (num ? "no" : "yes") << endl;
    delete raw;

    MyUniquePtr<int> num2(new int(5));
    num2.reset(new int(99));
    cout << "After reset: " << *num2 << endl;

    return 0;
}