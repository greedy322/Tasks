#include <iostream>
#include <string>
#include <utility>

#include "DynamicArray.h"

int main() {

	int raw_int[] = { 30, 10, 50, 20 };
	DynamicArray<int> arr_int(raw_int, 4);
	arr_int += 40;
	arr_int.Sort();
	std::cout << "int array (sorted):   " << arr_int << "\n";
	std::cout << "int Min: " << arr_int.GetMin() << ", Max: " << arr_int.GetMax() << "\n\n";

	DynamicArray<double> arr_dbl;
	arr_dbl += 3.14;
	arr_dbl += 1.5;
	arr_dbl += 2.71;
	arr_dbl.Sort();
	std::cout << "double array:         " << arr_dbl << "\n\n";

	DynamicArray<std::string> arr_str;
	arr_str += std::string("Banana");
	arr_str += std::string("Apple");
	arr_str += std::string("Cherry");
	arr_str.Sort();
	std::cout << "string array (sorted): " << arr_str << "\n";

	auto it = arr_str.begin();
	++it; 
	arr_str.Insert(it, "Apricot");
	std::cout << "After Insert Apricot:  " << arr_str << "\n";

	DynamicArray<std::string> moved_str = std::move(arr_str);
	std::cout << "Moved string array:    " << moved_str << "\n";

	return 0;
}