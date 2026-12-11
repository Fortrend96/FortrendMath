#include "fortrend/math/geometry.h"

#include <iostream>
#include <numbers>

int main()
{
    using namespace fortrend::math;

    const SVector3 vA{ 3.0, 4.0, 0.0 };
    const SVector3 vB{ 2.0, 0.0, 0.0 };

    const double dDotProduct = dot(vA, vB);

    double dAngleRadians = 0.0;

    SVector3 vProjected{};
    SVector3 vRejected{};

    if (!tryAngleBetween(vA, vB, dAngleRadians) ||
        !tryProject(vA, vB, vProjected) ||
        !tryReject(vA, vB, vRejected))
    {
        std::cerr << "Invalid vector operation\n";

        return 1;
    }

    const double dAngleDegrees = dAngleRadians * 180.0 / std::numbers::pi;

    std::cout << "Dot: " << dDotProduct << '\n';

    std::cout << "Angle: " << dAngleDegrees << " degrees\n";

    std::cout << "Projection: ("
        << vProjected.dX << ", "
        << vProjected.dY << ", "
        << vProjected.dZ << ")\n";

    std::cout << "Rejection: ("
        << vRejected.dX << ", "
        << vRejected.dY << ", "
        << vRejected.dZ << ")\n";

    const SVector3 vReconstructed = vProjected + vRejected;

    std::cout << "Reconstructed: ("
        << vReconstructed.dX << ", "
        << vReconstructed.dY << ", "
        << vReconstructed.dZ << ")\n";

    std::cout << "Orthogonality check: " << dot(vRejected, vB) << '\n';

    return 0;
}