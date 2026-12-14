#include "fortrend/math/geometry.h"

#include <algorithm>
#include <cmath>

namespace fortrend::math
{

    SVector3 operator+(const SVector3& vA, const SVector3& vB) noexcept
    {
        return {
            vA.dX + vB.dX,
            vA.dY + vB.dY,
            vA.dZ + vB.dZ
        };
    }

    SVector3 operator-(const SVector3& vA, const SVector3& vB) noexcept
    {
        return {
            vA.dX - vB.dX,
            vA.dY - vB.dY,
            vA.dZ - vB.dZ
        };
    }

    SVector3 operator-(const SVector3& vValue) noexcept
    {
        return {
            -vValue.dX,
            -vValue.dY,
            -vValue.dZ
        };
    }

    SVector3 operator*(const SVector3& vValue, double dScale) noexcept
    {
        return {
            vValue.dX * dScale,
            vValue.dY * dScale,
            vValue.dZ * dScale
        };
    }

    SVector3 operator*(double dScale, const SVector3& vValue) noexcept
    {
        return vValue * dScale;
    }

    SVector3 operator-(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return {
            ptA.dX - ptB.dX,
            ptA.dY - ptB.dY,
            ptA.dZ - ptB.dZ
        };
    }

    SPoint3 operator+(const SPoint3& ptPoint, const SVector3& vOffset) noexcept
    {
        return {
            ptPoint.dX + vOffset.dX,
            ptPoint.dY + vOffset.dY,
            ptPoint.dZ + vOffset.dZ
        };
    }

    SPoint3 operator-(const SPoint3& ptPoint, const SVector3& vOffset) noexcept
    {
        return {
            ptPoint.dX - vOffset.dX,
            ptPoint.dY - vOffset.dY,
            ptPoint.dZ - vOffset.dZ
        };
    }

    double lengthSquared(const SVector3& vValue) noexcept
    {
        return dot(vValue, vValue);
    }

    double length(const SVector3& vValue) noexcept
    {
        return std::hypot(vValue.dX, vValue.dY, vValue.dZ);
    }

    double distanceSquared(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return lengthSquared(ptB - ptA);
    }

    double distance(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return length(ptB - ptA);
    }

    bool tryNormalize(
        const SVector3& vValue,
        SVector3& vResult) noexcept
    {
        if (!std::isfinite(vValue.dX) ||
            !std::isfinite(vValue.dY) ||
            !std::isfinite(vValue.dZ))
        {
            return false;
        }

        const double dScale = std::max({
            std::abs(vValue.dX),
            std::abs(vValue.dY),
            std::abs(vValue.dZ)
            });

        if (dScale == 0.0)
        {
            return false;
        }

        const SVector3 vScaled{
            vValue.dX / dScale,
            vValue.dY / dScale,
            vValue.dZ / dScale
        };

        const double dLength = std::sqrt(
            vScaled.dX * vScaled.dX +
            vScaled.dY * vScaled.dY +
            vScaled.dZ * vScaled.dZ);

        vResult = {
            vScaled.dX / dLength,
            vScaled.dY / dLength,
            vScaled.dZ / dLength
        };

        return true;
    }

    bool almostEqual(double dA, double dB, double dAbsTolerance, double dRelTolerance) noexcept
    {
        // Проверяем аргументы согласно контракту.
        if (!std::isfinite(dA)
            || !std::isfinite(dB)
            || !std::isfinite(dAbsTolerance)
            || !std::isfinite(dRelTolerance)
            || dAbsTolerance < 0.0
            || dRelTolerance < 0.0
            || dRelTolerance > 1.0)
        {
            return false;
        }

        // Точно равные конечные значения.
        if (dA == dB)
        {
            return true;
        }

        const double dDifference = std::abs(dA - dB);

        const double dScale = std::max(std::abs(dA), std::abs(dB));

        const double dTolerance = std::max(dAbsTolerance, dRelTolerance * dScale);

        return dDifference <= dTolerance;
    }

    double dot(const SVector3& vA, const SVector3& vB) noexcept
    {
        return vA.dX * vB.dX + vA.dY * vB.dY + vA.dZ * vB.dZ;
    }

    bool tryAngleBetween(const SVector3& vA, const SVector3& vB, double& dAngleRadians) noexcept
    {
        SVector3 vUnitA{};
        SVector3 vUnitB{};

        if (!tryNormalize(vA, vUnitA) || !tryNormalize(vB, vUnitB))
        {
            return false;
        }

        double dCosVal = std::clamp(dot(vUnitA, vUnitB), -1.0, 1.0);

        dAngleRadians = std::acos(dCosVal);
        return true;
    }

    bool tryProject(const SVector3& vValue, const SVector3& vAxis, SVector3& vResult) noexcept
    {
        if (!std::isfinite(vValue.dX) ||
            !std::isfinite(vValue.dY) ||
            !std::isfinite(vValue.dZ))
        {
            return false;
        }

        SVector3 vUnitAxis{};

        if (!tryNormalize(vAxis, vUnitAxis))
        {
            return false;
        }

        const double dSignedLength = dot(vValue, vUnitAxis);

        if (!std::isfinite(dSignedLength))
        {
            return false;
        }

        const SVector3 vProjected =
            vUnitAxis * dSignedLength;

        if (!std::isfinite(vProjected.dX) ||
            !std::isfinite(vProjected.dY) ||
            !std::isfinite(vProjected.dZ))
        {
            return false;
        }

        vResult = vProjected;

        return true;
    }

    bool tryReject(const SVector3& vValue, const SVector3& vAxis, SVector3& vResult) noexcept
    {
        SVector3 vProjected{};

        if (!tryProject(vValue, vAxis, vProjected))
        {
            return false;
        }

        const SVector3 vRejected = vValue - vProjected;

        if (!std::isfinite(vRejected.dX) ||
            !std::isfinite(vRejected.dY) ||
            !std::isfinite(vRejected.dZ))
        {
            return false;
        }

        vResult = vRejected;

        return true;
    }

    bool tryClosestPointOnLine(
        const SPoint3& ptOrigin,
        const SVector3& vDirection,
        const SPoint3& ptQuery,
        SPoint3& ptResult
    ) noexcept
    {
        const SVector3 vOffset = ptQuery - ptOrigin;

        SVector3 vProjected{};

        if (!tryProject( vOffset, vDirection, vProjected))
        {
            return false;
        }

        ptResult = ptOrigin + vProjected;

        return true;
    }


    SVector3 cross(const SVector3& vA, const SVector3& vB) noexcept
    {
        return SVector3{
            vA.dY * vB.dZ - vA.dZ * vB.dY,
            vA.dZ * vB.dX - vA.dX * vB.dZ,
            vA.dX * vB.dY - vA.dY * vB.dX
        };
    }

    double scalarTripleProduct(const SVector3& vA, const SVector3& vB, const SVector3& vC) noexcept
    {
        return dot(vA, cross(vB, vC));
    }

    double triangleArea(const SPoint3& ptA, const SPoint3& ptB, const SPoint3& ptC) noexcept
    {
        SVector3 vAB = ptB - ptA;
        SVector3 vAC = ptC - ptA;

        return 0.5 * length(cross(vAB, vAC));
    }

    bool tryTriangleUnitNormal(
        const SPoint3& ptA, 
        const SPoint3& ptB,
        const SPoint3& ptC, 
        SVector3& vResult
    ) noexcept
    {
        SVector3 vAB = ptB - ptA;
        SVector3 vAC = ptC - ptA;

        SVector3 vUnitAB{};
        SVector3 vUnitAC{};

        if (!tryNormalize(vAB, vUnitAB) || !tryNormalize(vAC, vUnitAC))
        {
            return false;
        }

        return tryNormalize(cross(vUnitAB, vUnitAC), vResult);
    }

}