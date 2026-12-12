#include "fortrend/math/basis.h"

#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SBasis3 sBasis{
        {2.0, 0.0, 0.0},
        {1.0, 1.0, 0.0},
        {0.0, 0.0, 3.0}
    };

    const SVector3 vLocal{ 1.0, 3.0, 2.0 };

    const SVector3 vWorld =
        fromBasis(sBasis, vLocal);

    std::cout << "World vector: ("
        << vWorld.dX << ", "
        << vWorld.dY << ", "
        << vWorld.dZ << ")\n";

    SVector3 vRecovered{};

    if (!tryToBasis(
        sBasis,
        vWorld,
        vRecovered))
    {
        std::cerr << "Basis conversion failed\n";

        return 1;
    }

    std::cout << "Recovered local vector: ("
        << vRecovered.dX << ", "
        << vRecovered.dY << ", "
        << vRecovered.dZ << ")\n";

    const SBasis3 sInput{
        {1.0, 1.0, 0.0},
        {0.0, 1.0, 0.0},
        {1.0, 1.0, 2.0}
    };

    SBasis3 sResult{};

    if (!tryOrthonormalize(sInput, sResult))
    {
        std::cerr << "Orthonormalization failed\n";

        return 1;
    }

    std::cout << "Orthonormal basis:\n";

    std::cout << "X: ("
        << sResult.vX.dX << ", "
        << sResult.vX.dY << ", "
        << sResult.vX.dZ << ")\n";

    std::cout << "Y: ("
        << sResult.vY.dX << ", "
        << sResult.vY.dY << ", "
        << sResult.vY.dZ << ")\n";

    std::cout << "Z: ("
        << sResult.vZ.dX << ", "
        << sResult.vZ.dY << ", "
        << sResult.vZ.dZ << ")\n";

    std::cout << std::boolalpha
        << "Is orthonormal: "
        << isOrthonormal(sResult)
        << '\n';

    std::cout << "Orientation: "
        << scalarTripleProduct(
            sResult.vX,
            sResult.vY,
            sResult.vZ)
        << '\n';

    return 0;
}