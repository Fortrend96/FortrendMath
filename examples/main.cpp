#include "fortrend/math/norms.h"

#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SVector3 vValue{ 3.0, -4.0, 12.0 };

    std::cout << "Vector: ("
        << vValue.dX << ", "
        << vValue.dY << ", "
        << vValue.dZ << ")\n";

    std::cout << "L1 norm: "
        << normL1(vValue)
        << '\n';

    std::cout << "L2 norm: "
        << length(vValue)
        << '\n';

    std::cout << "LInf norm: "
        << normLInf(vValue)
        << '\n';

    const SPoint3 ptA{ 1.0, 2.0, 3.0 };
    const SPoint3 ptB{ 4.0, -2.0, 15.0 };

    std::cout << "\nDistances:\n";

    std::cout << "Manhattan: "
        << distanceL1(ptA, ptB)
        << '\n';

    std::cout << "Euclidean: "
        << length(ptB - ptA)
        << '\n';

    std::cout << "Chebyshev: "
        << distanceLInf(ptA, ptB)
        << '\n';

    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vB{ 1.0, 2.0, 2.0 };

    std::cout << "\nCauchy-Schwarz:\n";

    std::cout << "Dot product: "
        << dot(vA, vB)
        << '\n';

    std::cout << "Product of lengths: "
        << length(vA) * length(vB)
        << '\n';

    return 0;
}