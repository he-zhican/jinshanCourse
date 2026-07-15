#include<iostream>
#include<mutex>
#include<thread>
#include<fstream>

std::mutex mtx;
int buf[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,20 };

void ascendPrintArray() {
	while (true) {
		std::lock_guard<std::mutex> guard(mtx);
		for (int i = 0; i < 20; i++) {
			std::cout << buf[i] << " ";
		}
		std::cout << std::endl;
	}
}

void reversePrintArray() {
	while (true) {
		std::lock_guard<std::mutex> guard(mtx);
		std::reverse(buf, buf + 20);
	}
}

int main() {
    std::thread t1(ascendPrintArray);
    std::thread t2(reversePrintArray);

	t1.join();
    t2.join();
	return 0;
}