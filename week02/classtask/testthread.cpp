#include<iostream>
#include<thread>
#include<windows.h>

int global = 10;

int main() {

    int local = 20;
    // 创建线程1
    auto thread1 = std::thread([]() {
        int count = 5;
        while (count--) {
            global++;
            Sleep(1000);
            std::cout << global << std::endl;
        }
    });

    // 创建线程2
    auto thread2 = std::thread([](int* local) {
        (*local)++;
        std::cout<<*local<<std::endl;
    }, &local);

    thread1.join();
    thread2.join();
    printf("main thread local = %d, global = %d\n", local, global);

    return 0;
}