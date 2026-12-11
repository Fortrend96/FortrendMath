#pragma once

namespace fortrend::math
{
    struct SVector3
    {
        double dX = 0.0;
        double dY = 0.0;
        double dZ = 0.0;
    };

    struct SPoint3
    {
        double dX = 0.0;
        double dY = 0.0;
        double dZ = 0.0;
    };

    [[nodiscard]] SVector3 operator+(const SVector3& vA, const SVector3& vB) noexcept;
    [[nodiscard]] SVector3 operator-(const SVector3& vA, const SVector3& vB) noexcept;
    [[nodiscard]] SVector3 operator-(const SVector3& vValue) noexcept;
    [[nodiscard]] SVector3 operator*(const double dScale, const SVector3& vValue) noexcept;
    [[nodiscard]] SVector3 operator*(const SVector3& vValue, const double dScale) noexcept;

    [[nodiscard]] SVector3 operator-(const SPoint3& ptA, const SPoint3& ptB) noexcept;
    [[nodiscard]] SPoint3 operator+(const SPoint3& ptPoint, const SVector3& vOffset) noexcept;
    [[nodiscard]] SPoint3 operator-(const SPoint3& ptPoint, const SVector3& vOffset) noexcept;


    [[nodiscard]] double lengthSquared(const SVector3& vValue) noexcept;
    [[nodiscard]] double length(const SVector3& vValue) noexcept;
    [[nodiscard]] double distanceSquared(const SPoint3& ptA, const SPoint3& ptB) noexcept;
    [[nodiscard]] double distance(const SPoint3& ptA, const SPoint3& ptB) noexcept;
    [[nodiscard]] bool tryNormalize(const SVector3& vValue, SVector3& vResult) noexcept;
    [[nodiscard]] bool almostEqual(const double dA, const double dB, 
                                    double dAbsTolerance, double dRelTolerance) noexcept;

    [[nodiscard]] double dot(const SVector3& vA, const SVector3& vB) noexcept;
    [[nodiscard]] bool tryAngleBetween(const SVector3& vA, const SVector3& vB, double& dAngleRadians) noexcept;
    [[nodiscard]] bool tryProject(const SVector3& vValue, const SVector3& vAxis, SVector3& vResult) noexcept;
    [[nodiscard]] bool tryReject(const SVector3& vValue, const SVector3& vAxis, SVector3& vResult) noexcept;
    [[nodiscard]] bool tryClosestPointOnLine(const SPoint3& ptOrigin, const SVector3& vDirection, 
                                            const SPoint3& ptQuery, SPoint3& ptResult) noexcept;

    [[nodiscard]] SVector3 cross(const SVector3& vA, const SVector3& vB) noexcept;
    [[nodiscard]] double scalarTripleProduct(const SVector3& vA, const SVector3& vB, const SVector3& vC) noexcept;
    [[nodiscard]] double triangleArea(const SPoint3& ptA, const SPoint3& ptB, const SPoint3& ptC) noexcept;
    [[nodiscard]] bool tryTriangleUnitNormal(const SPoint3& ptA, const SPoint3& ptB,
                                            const SPoint3& ptC, SVector3& vResult) noexcept;
}