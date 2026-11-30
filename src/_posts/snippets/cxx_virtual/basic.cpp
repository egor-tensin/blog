#include <iostream>

struct A {
    A() {
        std::cout << "A\n";
        call_virtual_f();
        f();
    }

    ~A() {
        std::cout << "~A\n";
        call_virtual_f();
        f();
    }

    void call_virtual_f() {
        f();
    }

    virtual void f() {
        std::cout << "A::f\n";
    }
};

struct B : A {
    B() {
        std::cout << "B\n";
        call_virtual_f();
        f();
    }

    ~B() {
        std::cout << "~B\n";
        call_virtual_f();
        f();
    }

    void f() override {
        std::cout << "B::f\n";
    }
};

int main() {
    B b;

    std::cout << "Constructed\n";

    b.call_virtual_f();
    b.f();

    static_cast<A&>(b).call_virtual_f();
    static_cast<A&>(b).f();

    std::cout << "Exiting\n";
    return 0;
}
