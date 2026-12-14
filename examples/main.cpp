#include "fortrend/math/geometry.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace fortrend::math;


double lengthNaive(const SVector3& vValue) noexcept
{
    return std::sqrt(
        vValue.dX * vValue.dX +
        vValue.dY * vValue.dY +
        vValue.dZ * vValue.dZ);
}


double lengthScaled(const SVector3& vValue) noexcept
{
    if (!std::isfinite(vValue.dX) ||
        !std::isfinite(vValue.dY) ||
        !std::isfinite(vValue.dZ))
    {
        return std::hypot(vValue.dX, vValue.dY, vValue.dZ);
    }

    const double dScale = std::max({
        std::abs(vValue.dX),
        std::abs(vValue.dY),
        std::abs(vValue.dZ)
        });

    if (dScale == 0.0)
    {
        return 0.0;
    }

    const SVector3 vScaled{
        vValue.dX / dScale,
        vValue.dY / dScale,
        vValue.dZ / dScale
    };

    return dScale * std::sqrt(
        vScaled.dX * vScaled.dX +
        vScaled.dY * vScaled.dY +
        vScaled.dZ * vScaled.dZ
    );
}


template<typename T>
void printNumericLimits(const char* pszName)
{
    using TLimits = std::numeric_limits<T>;

    std::cout << pszName << '\n'
        << "Digits: "
        << TLimits::digits << '\n'
        << "Epsilon: "
        << TLimits::epsilon() << '\n'
        << "Minimum normal: "
        << TLimits::min() << '\n'
        << "Minimum subnormal: "
        << TLimits::denorm_min() << '\n'
        << "Maximum: "
        << TLimits::max() << "\n\n";
}


int main()
{
    std::cout << std::scientific
        << std::setprecision(9);

    printNumericLimits<float>("Float");
    printNumericLimits<double>("Double");

    const double dScales[]{
        1e-300,
        1e-200,
        1e-100,
        1.0,
        1e100,
        1e200,
        1e300
    };

    for (const double dScale : dScales)
    {
        const SVector3 vValue{
            3.0 * dScale,
            4.0 * dScale,
            0.0
        };

        std::cout << "Scale: "
            << dScale << '\n'
            << "Naive: "
            << lengthNaive(vValue) << '\n'
            << "Scaled: "
            << lengthScaled(vValue) << '\n'
            << "Hypot: "
            << length(vValue) << '\n';

        SVector3 vNormalized{};

        if (!tryNormalize(vValue, vNormalized))
        {
            std::cerr << "Normalization failed\n";
            return 1;
        }

        std::cout << "Normalized: ("
            << vNormalized.dX << ", "
            << vNormalized.dY << ", "
            << vNormalized.dZ << ")\n\n";
    }

    const float fA = 100'000'000.0f;
    const float fB = 100'000'001.0f;

    const float fNext = std::nextafter(
        fA,
        std::numeric_limits<float>::infinity());

    std::cout << "Float difference: "
        << fB - fA << '\n';

    std::cout << "Float spacing: "
        << fNext - fA << '\n';

    const double dA = 100'000'000.0;
    const double dB = 100'000'001.0;

    std::cout << "Double difference: "
        << dB - dA << '\n';

    std::cout << "Rebased float difference: "
        << static_cast<float>(dB - dA)
        << '\n';

    return 0;
}