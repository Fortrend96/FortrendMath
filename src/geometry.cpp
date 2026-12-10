#include "fortrend/math/geometry.h"

namespace fortrend::math
{
    SVector3 operator+(const SVector3& vA, const SVector3& vB) noexcept
    {
        return { vA.dX + vB.dX, vA.dY + vB.dY, vA.dZ + vB.dZ };
    }

    SVector3 operator-(const SVector3& vA, const SVector3& vB) noexcept
    {
        return { vA.dX - vB.dX, vA.dY - vB.dY, vA.dZ - vB.dZ };
    }

    SVector3 operator-(const SVector3& vValue) noexcept
    {
        return { -vValue.dX, -vValue.dY, -vValue.dZ };
    }

    SVector3 operator*(const double dScale, const SVector3& vValue) noexcept
    {
        return { vValue.dX * dScale, vValue.dY * dScale, vValue.dZ * dScale };
    }

    SVector3 operator*(const SVector3& vValue, const double dScale) noexcept
    {
        return dScale * vValue;
    }

    SVector3 operator-(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return { ptA.dX - ptB.dX, ptA.dY - ptB.dY, ptA.dZ - ptB.dZ };
    }

    SPoint3 operator+(const SPoint3& ptPoint, const SVector3& vOffset) noexcept
    {
        return { ptPoint.dX + vOffset.dX, ptPoint.dY + vOffset.dY, ptPoint.dZ + vOffset.dZ };
    }

    SPoint3 operator-(const SPoint3& ptPoint, const SVector3& vOffset) noexcept
    {
        return { ptPoint.dX - vOffset.dX, ptPoint.dY - vOffset.dY, ptPoint.dZ - vOffset.dZ };
    }
}