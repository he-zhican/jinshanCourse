#include <iostream>
#include "kcircle.h"

int main() {
	KCircle circle(3.0);
	std::cout << "Circle circumference: " << circle.getCircumference() << std::endl;
	std::cout << "Circle square: " << circle.getSquare() << std::endl;
	return 0;
}