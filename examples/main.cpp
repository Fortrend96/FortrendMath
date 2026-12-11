#include "fortrend/math/geometry.h"

#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SVector3 vA{ 1.0, 2.0, 3.0 };
    const SVector3 vB{ 4.0, 5.0, 6.0 };

    const SVector3 vCross =
        cross(vA, vB);

    std::cout << "Cross: ("
        << vCross.dX << ", "
        << vCross.dY << ", "
        << vCross.dZ << ")\n";

    std::cout << "Orthogonality A: "
        << dot(vA, vCross)
        << '\n';

    std::cout << "Orthogonality B: "
        << dot(vB, vCross)
        << '\n';

    const SPoint3 ptA{ 1.0, 1.0, 2.0 };
    const SPoint3 ptB{ 4.0, 1.0, 2.0 };
    const SPoint3 ptC{ 1.0, 5.0, 2.0 };

    SVector3 vNormal{};

    if (!tryTriangleUnitNormal(
        ptA, ptB, ptC, vNormal))
    {
        std::cerr << "Invalid triangle normal\n";

        return 1;
    }

    std::cout << "Triangle normal: ("
        << vNormal.dX << ", "
        << vNormal.dY << ", "
        << vNormal.dZ << ")\n";

    std::cout << "Triangle area: "
        << triangleArea(ptA, ptB, ptC)
        << '\n';

    const SVector3 vEdgeA{ 2.0, 0.0, 0.0 };
    const SVector3 vEdgeB{ 0.0, 3.0, 0.0 };
    const SVector3 vEdgeC{ 1.0, 1.0, 4.0 };

    const double dSignedVolume =
        scalarTripleProduct(
            vEdgeA,
            vEdgeB,
            vEdgeC);

    std::cout << "Signed volume: "
        << dSignedVolume
        << '\n';

    return 0;
}