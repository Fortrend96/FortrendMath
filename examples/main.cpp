#include "fortrend/math/affine.h"

#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SPoint3 ptA{ 0.0, 0.0, 2.0 };
    const SPoint3 ptB{ 4.0, 0.0, 2.0 };
    const SPoint3 ptC{ 0.0, 4.0, 2.0 };

    const SPoint3 ptMiddle = lerp(ptA, ptB, 0.5);

    std::cout << "Segment midpoint: ("
        << ptMiddle.dX << ", "
        << ptMiddle.dY << ", "
        << ptMiddle.dZ << ")\n";

    const SPoint3 ptExtrapolated = lerp(ptA, ptB, 1.5);

    std::cout << "Extrapolated point: ("
        << ptExtrapolated.dX << ", "
        << ptExtrapolated.dY << ", "
        << ptExtrapolated.dZ << ")\n";

    constexpr double dWeightB = 0.25;
    constexpr double dWeightC = 0.5;

    const SPoint3 ptTriangle = trianglePoint(ptA, ptB, ptC, dWeightB, dWeightC);

    std::cout << "Triangle point: ("
        << ptTriangle.dX << ", "
        << ptTriangle.dY << ", "
        << ptTriangle.dZ << ")\n";

    std::cout << std::boolalpha
        << "Convex weights: "
        << isConvexTriangleWeights(dWeightB, dWeightC)
        << '\n';

    const SVector3 vOffset{ 10.0, -20.0, 30.0 };

    const SPoint3 ptTranslated =
        trianglePoint( ptA + vOffset, ptB + vOffset, ptC + vOffset, dWeightB, dWeightC);

    std::cout << "Translated triangle point: ("
        << ptTranslated.dX << ", "
        << ptTranslated.dY << ", "
        << ptTranslated.dZ << ")\n";

    return 0;
}