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
        return
            vValue.dX * vValue.dX +
            vValue.dY * vValue.dY +
            vValue.dZ * vValue.dZ;
    }

    double length(const SVector3& vValue) noexcept
    {
        return std::hypot(
            vValue.dX,
            vValue.dY,
            vValue.dZ);
    }

    double distanceSquared(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return lengthSquared(ptB - ptA);
    }

    double distance(const SPoint3& ptA, const SPoint3& ptB) noexcept
    {
        return length(ptB - ptA);
    }

    bool tryNormalize(const SVector3& vValue, SVector3& vResult) noexcept
    {
        // Проверяем корректность входных компонент.
        if (!std::isfinite(vValue.dX)
            ||!std::isfinite(vValue.dY)
            ||!std::isfinite(vValue.dZ))
        {
            return false;
        }

        // Определяем масштаб исходного вектора.
        const double dScale = 
            std::max({ std::abs(vValue.dX), std::abs(vValue.dY), std::abs(vValue.dZ) });

        // Нулевой вектор не имеет направления.
        if (dScale == 0.0)
        {
            return false;
        }

        // Приводим компоненты к безопасному диапазону.
        const SVector3 vScaled{ 
            vValue.dX / dScale, 
            vValue.dY / dScale, 
            vValue.dZ / dScale 
        };

        const double dLength = length(vScaled);

        // Формируем единичный вектор.
        vResult = { vScaled.dX / dLength, vScaled.dY / dLength, vScaled.dZ / dLength };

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

        const double dDifference =  std::abs(dA - dB);

        const double dScale = std::max(std::abs(dA), std::abs(dB));

        const double dTolerance = std::max(dAbsTolerance, dRelTolerance * dScale);

        return dDifference <= dTolerance;
    }

}