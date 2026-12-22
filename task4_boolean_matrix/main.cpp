#include <iostream>
#include <sstream>

#include "BooleanMatrix.h"

int main() {

    BooleanMatrix m_default;
    BooleanMatrix m_fill(2, 4, true);

    const char* raw1[] = { "1101", "1010", "1110" };
    const char* raw2[] = { "1011", "0011", "1001" };
    BooleanMatrix m1(raw1, 3);
    BooleanMatrix m2(raw2, 3);
    
    std::cout << "m1:\n" << m1;
    std::cout << "m2:\n" << m2 << "\n";
    std::cout << "m1 weight:      " << m1.GetWeight() << "\n";
    std::cout << "m1 conjunction: " << m1.GetAllRowsConjunction() << "\n";

    std::cout << "m1 disjunction: " << m1.GetAllRowsDisjunction() << " (expected 1111)\n";
    std::cout << "Row 1 weight:   " << m1.GetRowWeight(1) << " (expected 2)\n\n";

    m1.InvertBit(1, 0); 
    m1.SetBit(1, 3, true); 
    std::cout << "InvertBit(1, 0) & SetBit(1, 3, true):\n" << m1 << "\n";

    std::cout << "m1 ^ m2:\n" << (m1 ^ m2) << "\n";
    std::cout << "~m2:\n" << (~m2) << "\n";

    BooleanMatrix m_xor(m1);
    m_xor ^= m2;
    std::cout << "m_xor ^= m2:\n" << m_xor << "\n";

    return 0;
}