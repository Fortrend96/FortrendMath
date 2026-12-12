#pragma once

#include "geometry.h"

namespace fortrend::math
{
    struct SBasis3
    {
        SVector3 vX{ 1.0, 0.0, 0.0 };
        SVector3 vY{ 0.0, 1.0, 0.0 };
        SVector3 vZ{ 0.0, 0.0, 1.0 };
    };

    [[nodiscard]] SVector3 fromBasis(
        const SBasis3& sBasis, 
        const SVector3& vLocal
    ) noexcept;
    
    [[nodiscard]] bool tryToBasis(
        const SBasis3& sBasis, 
        const SVector3& vWorld,
        SVector3& vResult, 
        double dMinAbsDet = 1e-12
    ) noexcept;

    [[nodiscard]] bool isOrthonormal(
        const SBasis3& sBasis, 
        double dTolerance = 1e-10
    ) noexcept;

    [[nodiscard]] bool tryOrthonormalize(
        const SBasis3& sInput, 
        SBasis3& sResult, 
        double dMinResidual = 1e-12
    ) noexcept;
}


