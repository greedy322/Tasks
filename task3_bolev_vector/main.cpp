#include <iostream>

#include "BolevVector.h"

int main() {

	BooleanVector v1("11010010");


	std::cout << "Initial v1: " << v1 << " (weight: " << v1.GetWeight() << ")\n";

	v1.InvertBit(0);
	v1.InvertBit(2);
	std::cout << "After InvertBit(0) and InvertBit(2): " << v1
		<< " (weight: " << v1.GetWeight() << ")\n";


	v1.SetBits(3, 3, true);
	std::cout << "After SetBits(3, 3, true):  " << v1
		<< " (weight: " << v1.GetWeight() << ")\n";

	v1.SetAll(true);
	std::cout << "After SetAll(true):         " << v1
		<< " (weight: " << v1.GetWeight() << ")\n";

	v1.SetAll(false);
	std::cout << "After SetAll(false):        " << v1
		<< " (weight: " << v1.GetWeight() << ")\n";

	return 0;
}