#include "fortrend/math/geometry.h"

#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SPoint3 ptCamera{ 10.0, 5.0, 2.0 };

    const SPoint3 ptTarget{ 13.0, 9.0, 2.0 };

    const SVector3 vOffset = ptTarget - ptCamera;

    SVector3 vDirection{};

    if (!tryNormalize(vOffset, vDirection))
    {
        std::cerr << "Direction is undefined\n";
        return 1;
    }

    std::cout << "Length squared: " << lengthSquared(vOffset) << '\n';

    std::cout << "Distance: " << distance(ptCamera, ptTarget) << '\n';

    std::cout << "Direction: (" 
        << vDirection.dX << ", "
        << vDirection.dY << ", "
        << vDirection.dZ << ")\n";

    std::cout << "Direction length: " << length(vDirection) << '\n';

    const bool bAlmostEqual = almostEqual(
        0.1 + 0.2,
        0.3,
        1e-15,
        1e-12
    );

    std::cout << std::boolalpha << "Almost equal: " << bAlmostEqual << '\n';
}