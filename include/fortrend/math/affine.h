#pragma once 

#include "geometry.h"

namespace fortrend::math 
{
    [[nodiscard]] SPoint3 lerp(const SPoint3& ptA, const SPoint3& ptB, double dT) noexcept;
    [[nodiscard]] SVector3 lerp(const SVector3& vA, const SVector3& vB, double dT) noexcept;

    [[nodiscard]] SPoint3 trianglePoint(const SPoint3& ptA, const SPoint3& ptB, const SPoint3& ptC, double dWeightB, double dWeightC) noexcept;
    [[nodiscard]] bool isConvexTriangleWeights(double dWeightB, double dWeightC) noexcept;
}