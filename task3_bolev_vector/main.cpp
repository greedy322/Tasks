#include <iostream>

#include "BolevVector.h"

int main() {

	BooleanVector v1("11010");
	BooleanVector v2("10110");
	BooleanVector v_ones(5, true);

	std::cout << "v1:     " << v1 << " (length: " << v1.GetLength() << ")\n";
	std::cout << "v2:     " << v2 << "\n";
	std::cout << "v_ones: " << v_ones << "\n\n";

	std::cout << "v1 & v2:  " << (v1 & v2) << "\n";
	std::cout << "v1 | v2:  " << (v1 | v2) << "\n";
	std::cout << "v1 ^ v2:  " << (v1 ^ v2) << "\n";
	std::cout << "~v1:      " << (~v1) << "\n\n";

	std::cout << "v1 << 2:  " << (v1 << 2) << "\n";
	std::cout << "v1 >> 2:  " << (v1 >> 2) << "\n\n";

	v1.SetBit(2, true);
	std::cout << "v1 after SetBit(2, true): " << v1 << "\n";
	v1.Swap(v2);
	std::cout << "Swap: v1 = " << v1 << ", v2 = " << v2 << "\n";

	return 0;
}