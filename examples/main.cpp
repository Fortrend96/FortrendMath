#include "fortrend/math/matrix.h"

#include <array>
#include <iostream>

using namespace fortrend::math;


template<std::size_t N>
void printMatrix(const SMatrix<N>& mMatrix)
{
    for (std::size_t nRow = 0; nRow < N; ++nRow)
    {
        for (std::size_t nColumn = 0; nColumn < N; ++nColumn)
        {
            std::cout << mMatrix.at(nRow, nColumn) << ' ';
        }

        std::cout << '\n';
    }
}


template<std::size_t N>
void printVector(const std::array<double, N>& aVector)
{
    std::cout << '(';

    for (std::size_t i = 0; i < N; ++i)
    {
        if (i != 0)
        {
            std::cout << ", ";
        }

        std::cout << aVector[i];
    }

    std::cout << ")\n";
}


int main()
{
    const SMatrix2 mA{ {
        1.0, 2.0,
        3.0, 4.0
    } };

    const SMatrix2 mB{ {
        5.0, 6.0,
        7.0, 8.0
    } };

    std::cout << "A * B:\n";
    printMatrix(mA * mB);

    std::cout << "\nB * A:\n";
    printMatrix(mB * mA);

    const SMatrix3 mRotation{ {
         0.0, -1.0, 0.0,
         1.0,  0.0, 0.0,
         0.0,  0.0, 1.0
    } };

    const std::array<double, 3> aVector{3.0, 4.0, 7.0 };

    std::cout << "\nRotated vector:\n";
    printVector(mRotation * aVector);

    const SMatrix4 mTranslation{ {
        1.0, 0.0, 0.0, 10.0,
        0.0, 1.0, 0.0, 20.0,
        0.0, 0.0, 1.0, 30.0,
        0.0, 0.0, 0.0,  1.0
    } };

    const std::array<double, 4> aPoint{ 1.0, 2.0, 3.0, 1.0 };

    const std::array<double, 4> aDirection{ 1.0, 2.0, 3.0, 0.0 };

    std::cout << "\nTranslated point:\n";
    printVector(mTranslation * aPoint);

    std::cout << "\nTranslated direction:\n";
    printVector(mTranslation * aDirection);

    return 0;
}