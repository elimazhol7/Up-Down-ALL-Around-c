#include <iostream>
#include "array3D.h"
using namespace std;

int main() {
    Array3D A(3,4,2);
    int v = 1;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 2; k++)
                A(i,j,k) = v++;

    cout << "Array A:\n" << A << "\n";

    cout << "A(1):\n" << A(1) << "\n";
    cout << "A(1,2):\n" << A(1,2) << "\n";
    cout << "A(1,2,1) = " << A(1,2,1) << "\n\n";

    Array3D B(3,2);
    Array3D result = A + B;

    cout << "A + B:\n" << result << "\n";

    Array3D C(3,4);
    Array3D D(3);

    cout << "C transpose:\n";
    cout << C.transpose() << "\n";

    return 0;
}
