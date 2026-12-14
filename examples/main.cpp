#include "fortrend/math/trigonometry.h"

#include <cmath>
#include <iomanip>
#include <iostream>

int main()
{
    using namespace fortrend::math;

    std::cout << std::fixed
        << std::setprecision(6);

    const double dAngle = toRadians(90.0);

    std::cout << "90 degrees in radians: "
        << dAngle << '\n';

    const SVector3 vValue{ 3.0, 4.0, 7.0 };

    const SVector3 vRotated =
        rotateAroundZ(vValue, dAngle);

    std::cout << "Rotated vector: ("
        << vRotated.dX << ", "
        << vRotated.dY << ", "
        << vRotated.dZ << ")\n";

    const double dWrapped =
        wrapRadians(toRadians(-30.0));

    std::cout << "Wrapped angle: "
        << toDegrees(dWrapped)
        << " degrees\n";

    double dHeading = 0.0;

    if (!tryHeadingXY(vValue, dHeading))
    {
        std::cerr << "Invalid XY direction\n";
        return 1;
    }

    std::cout << "Heading: "
        << toDegrees(dHeading)
        << " degrees\n";

    const SVector3 vOrbit = orbitOffset(
        10.0,
        toRadians(45.0),
        toRadians(30.0));

    std::cout << "Orbit offset: ("
        << vOrbit.dX << ", "
        << vOrbit.dY << ", "
        << vOrbit.dZ << ")\n";

    const double dFovY = toRadians(60.0);
    const double dDistance = 10.0;

    const double dVisibleHeight =
        2.0 * dDistance *
        std::tan(dFovY * 0.5);

    std::cout << "Visible height: "
        << dVisibleHeight << '\n';

    return 0;
}