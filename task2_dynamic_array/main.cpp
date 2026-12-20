#include <iostream>
#include <string>
#include <utility>

#include "IntDynamicArray.h"
#include "DynamicArray.h"

int main() {
	
	std::cout << " S 1: IntDynamicArray\n\n";

	int raw[] = { 50, 20, 80, 10, 90 };
	IntDynamicArray int_arr(raw, 5);
	std::cout << "Initial:       " << int_arr << "\n";

	int_arr.Insert(2, 99);
	int_arr.RemoveAt(2);
	int_arr.Sort();
	std::cout << "Sorted:        " << int_arr << "\n";
	std::cout << "Min=" << int_arr.GetMin() << ", Max=" << int_arr.GetMax() << "\n";

	int_arr += 100;
	int_arr.Insert(int_arr.begin(), 5);
	std::cout << "With += & it:  " << int_arr << "\n";

	IntDynamicArray moved_int = std::move(int_arr);
	std::cout << "Moved Stage 1: " << moved_int << "\n\n";

	std::cout << "S 2: DynamicArray<T>\n\n";

	// 1. int
	DynamicArray<int> t_int(raw, 5);
	t_int.Sort();
	std::cout << "Template<int>:    " << t_int << "\n";

	// 2. double
	DynamicArray<double> t_dbl;
	t_dbl += 3.14;
	t_dbl += 1.25;
	t_dbl += 2.71;
	t_dbl.Sort();
	std::cout << "Template<double>: " << t_dbl << "\n";

	// 3. std::string
	DynamicArray<std::string> t_str;
	t_str += std::string("Banana");
	t_str += std::string("Apple");
	t_str += std::string("Cherry");
	t_str.Sort();
	std::cout << "Template<string>: " << t_str << "\n";

	auto it = t_str.begin();
	++it;
	t_str.Insert(it, "Apricot");
	std::cout << "String + Insert:  " << t_str << "\n";

	DynamicArray<std::string> moved_str = std::move(t_str);
	std::cout << "Moved Template:   " << moved_str << "\n";

	return 0;
}