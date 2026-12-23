#include <iostream>
#include <sstream>

#include "BooleanMatrix.h"

int main() {

    BooleanMatrix m_empty;
    BooleanMatrix m_fill(2, 4, true);

    const char* raw1[] = { "1101", "1010", "1110" };
    const char* raw2[] = { "1011", "0011", "1001" };
    BooleanMatrix m1(raw1, 3);
    BooleanMatrix m2(raw2, 3);
    BooleanMatrix m_copy(m1);

    std::cout << "m_empty rows=" << m_empty.GetRows() << "\n";
    std::cout << "m_fill(2, 4, true):\n" << m_fill << "\n";
    std::cout << "m1 (" << m1.GetRows() << "x" << m1.GetCols()
        << ", weight=" << m1.GetWeight() << "):\n" << m1 << "\n";

    std::istringstream iss("2 3 101 010");
    BooleanMatrix m_in;
    iss >> m_in;
    m_copy = m_in;
    m_copy.Swap(m_fill);
    std::cout << "Stream input swapped with m_fill:\n" << m_copy << "\n";

    std::cout << "m1 Conjunction: " << m1.GetAllRowsConjunction() << "\n";
    std::cout << "m1 & m2:\n" << (m1 & m2) << "\n";
    std::cout << "m1 | m2:\n" << (m1 | m2) << "\n";

    BooleanMatrix m_ops(m1);
    m_ops &= m2;
    m_ops |= m2;
    std::cout << "After &= and |= with m2:\n" << m_ops << "\n";

    std::cout << "m1 Disjunction: " << m1.GetAllRowsDisjunction() << "\n";
    std::cout << "m1 row 1 weight: " << m1.GetRowWeight(1) << "\n";

    m1.InvertBit(1, 0);
    m1.SetBit(1, 3, true);
    std::cout << "m1 after InvertBit(1,0) & SetBit(1,3,true):\n" << m1 << "\n";

    std::cout << "m1 ^ m2:\n" << (m1 ^ m2) << "\n";
    BooleanMatrix m_xor(m1);
    m_xor ^= m2;
    std::cout << "m_xor ^= m2:\n" << m_xor << "\n";
    std::cout << "~m2:\n" << (~m2) << "\n";

    BooleanMatrix m_white(3, 6, false);
    std::cout << "Initial m_white (3x6):\n" << m_white << "\n";

    m_white.SetBits(0, 1, 4, true);    
    m_white.InvertBits(1, 2, 3);       
    m_white[2][5] = true;             
    std::cout << "After SetBits(0,1,4,true), InvertBits(1,2,3), [2][5]=1:\n" << m_white << "\n";

    BooleanVector incoming = m_white.GetAllRowsDisjunction();
    std::cout << "Disjunction (incoming edges): " << incoming << "\n";
    std::cout << "Vertices with 0 in-degree: ";
    for (int i = 0; i < incoming.GetLength(); ++i) {
        if (!incoming[i]) std::cout << i << " ";
    }
    std::cout << "\n";

    return 0;
}