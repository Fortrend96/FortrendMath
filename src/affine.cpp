#include "fortrend/math/affine.h"

#include <cmath>

namespace fortrend::math
{

    SPoint3 lerp(
        const SPoint3& ptA,
        const SPoint3& ptB,
        double dT) noexcept
    {
        return {
            std::lerp(ptA.dX, ptB.dX, dT),
            std::lerp(ptA.dY, ptB.dY, dT),
            std::lerp(ptA.dZ, ptB.dZ, dT)
        };
    }


    SVector3 lerp(
        const SVector3& vA,
        const SVector3& vB,
        double dT) noexcept
    {
        return {
            std::lerp(vA.dX, vB.dX, dT),
            std::lerp(vA.dY, vB.dY, dT),
            std::lerp(vA.dZ, vB.dZ, dT)
        };
    }


    SPoint3 trianglePoint(
        const SPoint3& ptA,
        const SPoint3& ptB,
        const SPoint3& ptC,
        double dWeightB,
        double dWeightC) noexcept
    {
        return
            ptA +
            (ptB - ptA) * dWeightB +
            (ptC - ptA) * dWeightC;
    }


    bool isConvexTriangleWeights(
        double dWeightB,
        double dWeightC) noexcept
    {
        return
            std::isfinite(dWeightB) &&
            std::isfinite(dWeightC) &&
            dWeightB >= 0.0 &&
            dWeightC >= 0.0 &&
            dWeightB + dWeightC <= 1.0;
    }

}