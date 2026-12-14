#include "fortrend/math/trigonometry.h"

#include <cmath>
#include <numbers>

namespace fortrend::math
{

    double toRadians(
        double dDegrees) noexcept
    {
        return dDegrees *
            (std::numbers::pi_v<double> / 180.0);
    }


    double toDegrees(
        double dRadians) noexcept
    {
        return dRadians *
            (180.0 / std::numbers::pi_v<double>);
    }


    double wrapRadians(
        double dAngle) noexcept
    {
        constexpr double dPeriod =
            2.0 * std::numbers::pi_v<double>;

        double dWrapped =
            std::fmod(dAngle, dPeriod);

        if (dWrapped < 0.0)
        {
            dWrapped += dPeriod;
        }

        if (dWrapped >= dPeriod ||
            dWrapped == 0.0)
        {
            return 0.0;
        }

        return dWrapped;
    }


    SVector3 rotateAroundZ(
        const SVector3& vValue,
        double dAngle) noexcept
    {
        const double dCos = std::cos(dAngle);
        const double dSin = std::sin(dAngle);

        return {
            vValue.dX * dCos - vValue.dY * dSin,
            vValue.dX * dSin + vValue.dY * dCos,
            vValue.dZ
        };
    }


    bool tryHeadingXY(
        const SVector3& vValue,
        double& dAngle) noexcept
    {
        if (!std::isfinite(vValue.dX) ||
            !std::isfinite(vValue.dY) ||
            (vValue.dX == 0.0 &&
                vValue.dY == 0.0))
        {
            return false;
        }

        dAngle = std::atan2(
            vValue.dY,
            vValue.dX);

        return true;
    }


    SVector3 orbitOffset(
        double dRadius,
        double dAzimuth,
        double dElevation) noexcept
    {
        const double dHorizontal =
            dRadius * std::cos(dElevation);

        return {
            dHorizontal * std::cos(dAzimuth),
            dHorizontal * std::sin(dAzimuth),
            dRadius * std::sin(dElevation)
        };
    }

}