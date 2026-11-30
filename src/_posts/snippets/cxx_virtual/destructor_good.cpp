#include <iostream>

struct A {
    A() { std::cout << "A\n"; }

    virtual ~A() { std::cout << "~A\n"; }
};

struct B : A {
    B() { std::cout << "B\n"; }

    ~B() { std::cout << "~B\n"; }
};

int main() {
    A* a = new B;
    delete a;
    return 0;
}
