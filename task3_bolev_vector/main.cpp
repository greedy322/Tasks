#include <iostream>

#include "BolevVector.h"

int main() {

	BooleanVector v1("11010010");
	BooleanVector v2("10110100");
	std::cout << "v1:       " << v1 << " (weight: " << v1.GetWeight() << ")\n";
	std::cout << "v2:       " << v2 << " (weight: " << v2.GetWeight() << ")\n";
	std::cout << "v1 & v2:  " << (v1 & v2) << "\n";
	std::cout << "v1 | v2:  " << (v1 | v2) << "\n";
	std::cout << "v1 ^ v2:  " << (v1 ^ v2) << "\n";
	std::cout << "v1 << 2:  " << (v1 << 2) << "\n\n";

	std::cout << "Test BitReference \n";
	BooleanVector vec("00000000");
	std::cout << "Initial vec:          " << vec << "\n";

	vec[1] = true;     
	vec[3] = 1;        
	vec[5] = vec[1];   
	std::cout << "After vec[1]=1,[3]=1,[5]=vec[1]: " << vec << "\n";

	vec[0] = ~vec[1];  
	vec[2] = ~vec[0];  
	vec[3] &= false;  
	vec[4] |= true;    
	vec[5] ^= true;    
	std::cout << "After bit ops (=, ~, &=, |=, ^=): " << vec << "\n";

	
	std::cout << "vec[2] == true:   " << (vec[2] == true ? "yes" : "no") << "\n";
	std::cout << "vec[2] == vec[4]: " << (vec[2] == vec[4] ? "yes" : "no") << "\n";

	const BooleanVector& const_vec = vec;
	std::cout << "Const read [4]:   " << const_vec[4] << " (weight: " << const_vec.GetWeight() << ")\n";

	return 0;
}