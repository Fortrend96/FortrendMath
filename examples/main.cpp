#include "fortrend/math/geometry.h"

#include <iostream>

int main()
{
    using fortrend::math::SPoint3;
    using fortrend::math::SVector3;

    const SPoint3 ptCamera{ 10.0, 5.0, 2.0 };
    const SPoint3 ptTarget{ 13.0, 9.0, 2.0 };

    const SVector3 vDirection = ptTarget - ptCamera;

    const SPoint3 ptMiddle = ptCamera + 0.5 * vDirection;

    std::cout << "Direction: ("
        << vDirection.dX << ", "
        << vDirection.dY << ", "
        << vDirection.dZ << ")\n";

    std::cout << "Midpoint: ("
        << ptMiddle.dX << ", "
        << ptMiddle.dY << ", "
        << ptMiddle.dZ << ")\n";

    return 0;
}