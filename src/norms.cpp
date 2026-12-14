#include "fortrend/math/norms.h"

#include <algorithm>
#include <cmath>

namespace fortrend::math
{
    double normL1(const SVector3& vValue) noexcept
    {
        return std::abs(vValue.dX) + std::abs(vValue.dY) + std::abs(vValue.dZ);
    }


    double normLInf(const SVector3& vValue) noexcept
    {
        return std::max({ std::abs(vValue.dX), std::abs(vValue.dY), std::abs(vValue.dZ) });
    }


    double distanceL1(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return normL1(ptB - ptA);
    }


    double distanceLInf(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return normLInf(ptB - ptA);
    }

}