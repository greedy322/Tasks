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
    BooleanMatrix m_copy(m1);

    std::cout << "m_default rows=" << m_default.GetRows() << "\n";
    std::cout << "m_fill(2, 4, true):\n" << m_fill << "\n";
    std::cout << "m1 (rows=" << m1.GetRows() << ", cols=" << m1.GetCols()
        << ", weight=" << m1.GetWeight() << "):\n" << m1 << "\n";
    std::cout << "m_copy:\n" << m_copy << "\n";

    m_default = m_fill;
    std::cout << "After m_default = m_fill:\n" << m_default << "\n";

    std::istringstream iss("2 3 101 010");
    BooleanMatrix m_in;
    iss >> m_in;
    std::cout << "Stream input (2x3):\n" << m_in << "\n";

    m_in.Swap(m_fill);
    std::cout << "After Swap(m_in, m_fill), m_in:\n" << m_in << "\n";

    std::cout << "Conjunction of m1 rows: " << m1.GetAllRowsConjunction()
        << " (expected 1000)\n\n";

    std::cout << "m1 & m2:\n" << (m1 & m2) << "\n";
    std::cout << "m1 | m2:\n" << (m1 | m2) << "\n";

    BooleanMatrix m_ops(m1);
    m_ops &= m2;
    std::cout << "m_ops &= m2:\n" << m_ops << "\n";
    m_ops |= m2;
    std::cout << "m_ops |= m2:\n" << m_ops << "\n";

    m1[0][2] = true; 
    std::cout << "After m1[0][2] = true:\n" << m1 << "\n";

    return 0;
}