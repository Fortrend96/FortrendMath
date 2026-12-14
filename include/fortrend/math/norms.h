#pragma once

#include "fortrend/math/geometry.h"

namespace fortrend::math
{

    [[nodiscard]] double normL1(const SVector3& vValue) noexcept;

    [[nodiscard]] double normLInf(const SVector3& vValue) noexcept;

    [[nodiscard]] double distanceL1(const SPoint3& ptA, const SPoint3& ptB) noexcept;

    [[nodiscard]] double distanceLInf(const SPoint3& ptA, const SPoint3& ptB) noexcept;

}