#pragma once

#include "fortrend/math/geometry.h"

namespace fortrend::math
{
    [[nodiscard]] double toRadians(double dDegrees) noexcept;
    [[nodiscard]] double toDegrees(double dRadians) noexcept;

    [[nodiscard]] double wrapRadians(double dAngle) noexcept;

    [[nodiscard]] SVector3 rotateAroundZ(const SVector3& vValue, double dAngle) noexcept;

    [[nodiscard]] bool tryHeadingXY(const SVector3& vValue, double& dAngle) noexcept;

    [[nodiscard]] SVector3 orbitOffset(double dRadius, double dAzimuth, double dElevation) noexcept;
}