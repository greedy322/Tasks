#include <iostream>
#include <vector>

#include "BitwiseSort.h"

int main() {

	std::vector<int> arr = { 12, -5, 8, 1, 7, -10, 3, 10, 0, -1 };

	for (int x : arr) std::cout << x << " ";
	std::cout << "\n";
	std::cout << "IsSorted before: " << (IsSorted(arr) ? "Yes" : "No") << "\n\n";

	BitwiseSort(arr);

	for (int x : arr) std::cout << x << " ";
	std::cout << "\n";
	std::cout << "IsSorted after:  " << (IsSorted(arr) ? "Yes" : "No") << "\n";

	return 0;
}