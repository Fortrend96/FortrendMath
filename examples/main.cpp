#include <fortrend/math/matrix_basis.h>

#include <array>
#include <iostream>

int main()
{
    using namespace fortrend::math;

    const SMatrix2 mSource
    { {
        2.0, 1.0,
        0.0, 1.0
    } };

    const SMatrix2 mTarget
    { {
        0.0, -1.0,
        1.0,  0.0
    } };

    const std::array<double, 2> aSourceCoordinates
    {
        1.0, 3.0
    };

    SMatrix2 mConversion{};

    if (!tryChangeBasis(
        mSource,
        mTarget,
        1e-12,
        mConversion))
    {
        std::cerr << "Invalid coordinate basis\n";

        return 1;
    }

    const auto aTargetCoordinates =
        mConversion * aSourceCoordinates;

    const auto aWorldFromSource =
        mSource * aSourceCoordinates;

    const auto aWorldFromTarget =
        mTarget * aTargetCoordinates;

    std::cout
        << "Target coordinates: "
        << aTargetCoordinates[0] << ", "
        << aTargetCoordinates[1] << '\n';

    std::cout
        << "World from source: "
        << aWorldFromSource[0] << ", "
        << aWorldFromSource[1] << '\n';

    std::cout
        << "World from target: "
        << aWorldFromTarget[0] << ", "
        << aWorldFromTarget[1] << '\n';

    return 0;
}