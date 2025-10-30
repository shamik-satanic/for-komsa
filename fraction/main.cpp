#include "fraction.h"

int main()
{
    fraction f0(2, 1);
    fraction f1(4, 1);
    fraction f2(3, 4);
    fraction f3(1, -8);
    fraction f4(6, 1);
    fraction result_of_f3_and_f4 = f3 / f4;

    fraction f30(0);
    fraction f20(1, -2);
    std::cout << (f30 -= f20) << std::endl;
    std::cout << (f30 -= f20) << std::endl;


    fraction f6(1, 2);
    fraction f7(1, -48);
    fraction result_of_f6_and_f7 = f6 + f7;


    fraction eps(1, 1000000);

    fraction frac_of_1(1, 1);


    fraction f_pi = calculate_pi(eps);
    fraction f_e = calculate_e(eps);

    f_pi /= f1;

    fraction f2_sin = f_pi.sin(eps);
    std::cout << "sin(pi/4) = " << f2_sin << '\n';
    fraction f2_cos = f_pi.cos(eps);
    std::cout << "cos(pi/4) = " << f2_cos << '\n';

    fraction frac_of_9(9, 1);
    fraction f_root = frac_of_9.root(2, eps);
    std::cout << "number e = " << f_e << '\n';

    return 0;
}