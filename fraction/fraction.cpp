#include "fraction.h"
fraction::fraction() : _numerator(0), _denominator(1)
{}

fraction::fraction(bigint const &numerator, bigint const &denominator)
{
    if (denominator == 0)
    {
        throw std::invalid_argument("Demonimator can not be 0");
    }

    _numerator = bigint_abs(numerator);
    _denominator = bigint_abs(denominator);

    if (_numerator == 0)
    {
        _denominator = 1;
        return;
    }

    _denominator *= (((numerator > 0) ^ (denominator > 0))
                     ? -1
                     : 1);

    mutual_simplicity();
}

fraction::fraction(bigint const &other):
        _numerator(bigint_abs(other)), _denominator(other < 0 ? -1 : 1)
{}

fraction::fraction(int other):fraction(bigint(other))
{}

fraction::fraction(fraction const &other)
{
    _numerator = bigint_abs(other._numerator);

    _denominator = other._denominator;
}

fraction &fraction::operator=(fraction const &other)
{
    if (this == &other)
    {
        return *this;
    }

    _numerator = other._numerator;
    _denominator = other._denominator;

    return *this;
}

fraction::~fraction()
{

}


bigint fraction::gcd(bigint enumerator, bigint const &denominator)
{
    bigint abs_denominator = bigint_abs(denominator);

    while (abs_denominator != 0)
    {
        bigint temp = abs_denominator;
        abs_denominator = enumerator % abs_denominator;
        enumerator = std::move(temp);
    }
    return enumerator;
}

bigint fraction::bigint_abs(bigint const &val)
{
    return (val < 0 ?
            -val : val);
}

/*
bigint fraction::lcm(bigint denom1, bigint denom2)
{
    return (bigint_abs(denom1 * denom2) /
    gcd(denom1, denom2));
}*/

fraction fraction::abs() const
{
    return sign() == 1 ?
           (*this) : -(*this);
}

void fraction::mutual_simplicity()
{
    if (_numerator == 0)
    {
        _denominator = 1;
        return;
    }

    if (_numerator < 0)
    {
        _numerator = -_numerator;
        _denominator = -_denominator;
    }

    bigint divider = gcd(
            _numerator, bigint_abs(_denominator));
    if (divider == 1)
    {
        return;
    }

    _numerator /= divider;
    _denominator /= divider;
}

fraction &fraction::operator+=(
        fraction const &other)
{
    _numerator *= other._denominator;

    bigint new_other_numerator = other._numerator * _denominator;

    _numerator += new_other_numerator;
    _denominator *= other._denominator;

    mutual_simplicity();
    return *this;
}

fraction fraction::operator+(
        fraction const &other) const
{
    fraction temp = *this;
    temp += other;

    return temp;
}

fraction &fraction::operator-=(
        fraction const &other)
{
    fraction temp = -other;
    *this += temp;

    return *this;
}

fraction fraction::operator-(
        fraction const &other) const
{
    fraction temp = *this;
    temp -= other;

    return temp;
}

fraction &fraction::operator*=(
        fraction const &other)
{
    _numerator *= other._numerator;
    _denominator *= other._denominator;

    mutual_simplicity();
    return *this;
}

fraction fraction::operator*(
        fraction const &other) const
{
    fraction temp = *this;
    temp *= other;

    return temp;
}

fraction &fraction::operator/=(
        fraction const &other)
{
    _numerator *= other._denominator;
    _denominator *= other._numerator;

    mutual_simplicity();
    return *this;
}

fraction fraction::operator/(
        fraction const &other) const
{
    fraction temp = *this;
    temp /= other;

    return temp;
}

fraction fraction::operator-() const
{
    fraction temp = *this;
    temp._denominator = -temp._denominator;
    return temp;
}

int fraction::sign() const
{
    if (_numerator == 0)
    {
        return 0;
    }

    return _denominator < 0 ?
           -1 : 1;
}

bool fraction::operator==(
        fraction const &other) const
{
    return (_numerator == other._numerator &&
            _denominator == other._denominator);
}

bool fraction::operator!=(
        fraction const &other) const
{
    return !(*this == other);
}

bool fraction::operator>=(
        fraction const &other) const
{
    return !(*this < other);
}

bool fraction::operator>(
        fraction const &other) const
{
    bigint this_new_numerator = _numerator * other._denominator;
    bigint other_new_numerator = other._numerator * _denominator;

    return (this_new_numerator > other_new_numerator);
}

bool fraction::operator<=(
        fraction const &other) const
{
    return !(*this > other);
}

bool fraction::operator<(
        fraction const &other) const
{
    bigint this_new_numerator = _numerator * other._denominator;
    bigint other_new_numerator = other._numerator * _denominator;

    return (this_new_numerator < other_new_numerator);
}

std::ostream &operator<<(std::ostream &stream, fraction const &num)
{
    if (num == 0)
    {
        stream << 0;
        return stream;
    }
    if (num._denominator < 0)
    {
        stream << "-";
    }

    if (fraction::bigint_abs(num._denominator) != 1)
    {
        stream << num._numerator << "/" << fraction::bigint_abs(num._denominator);
    }

    else
    {
        stream << num._numerator;
    }
    return stream;
}


std::istream &operator>>(
        std::istream &stream,
        fraction &obj)
{

    return stream;
}

fraction calculate_pi(
        const fraction &epsilon)
{
    fraction frac_1(1, 1);
    fraction pi = fraction(frac_1.fraction::arctg(epsilon) * 4);
    pi.mutual_simplicity();
    return pi;
}

fraction calculate_e(const fraction &epsilon)
{
    fraction e = 1;
    fraction term  = e;
    int k = 1;

    while(term > epsilon)
    {
        term /= k++;
        e += term;
    }
    return e;
}

fraction fraction::sin(
        fraction const &epsilon) const
{
    fraction x = *this;
    fraction term = x;
    fraction result = term;

    fraction squared_x = x * x;

    bigint n = 1;

    while (term.abs() > epsilon)
    {
        fraction numer = -term  / (fraction(n * 2) * fraction(n * 2 + 1));
        fraction denom = fraction(n * 2) * fraction(n * 2 + 1);
        term = numer / denom;
        result += term;
        ++n;
    }

    return result;
}

fraction fraction::cos(
        fraction const &epsilon) const
{
    fraction x = *this;
    fraction term = 1;
    fraction result = term;

    bigint n = 1;

    while (term.abs() > epsilon)
    {
        fraction numer = -term * x * x;
        fraction denom = fraction((n * 2 - 1) * (n * 2));
        term = numer / denom;
        result += term;
        ++n;
    }

    return result;
}

fraction fraction::N_Bernoulli_number() const{
    return fraction(0);
}

fraction fraction::tg(
        fraction const &epsilon) const
{
    fraction x = *this;
    fraction result = x;
    fraction term = x;
    bigint n = 1;


    return result;
}


fraction fraction::ctg(
        fraction const &epsilon) const
{
    fraction x = *this;

    if (x == fraction(0))
    {
        throw std::domain_error("ctg(0) is undefined (approaches infinity)");
    }

    fraction term = fraction(1) / x;
    fraction result = term;

    bigint n = 0;
    fraction x_squared = x * x;
    fraction power_term = x;

    while (term.abs() > epsilon /*&& n < ctg_coeffs.size()*/)
    {
        power_term = power_term * x_squared;
        //    term = power_term * ctg_coeffs[n];
        result += term;
        ++n;
    }

    return result;
}

fraction fraction::sec(
        fraction const &epsilon) const
{
    return (fraction(1) / cos(epsilon));
}

fraction fraction::cosec(
        fraction const &epsilon) const
{
    return (fraction(1) / sin(epsilon));
}

fraction fraction::arcsin(
        fraction const &epsilon) const
{
    fraction x = *this;
    if (x.abs() > fraction(1))
    {
        throw std::domain_error("arcsin(x) requires |x| <= 1");
    }

    fraction term = x;
    fraction result = term;
    fraction x_squared = x * x;
    bigint n = 1;

    while (term.abs() > epsilon)
    {
        term = term * x * x * fraction((2*n - 1) * (2*n - 1) / (2*n * (2*n + 1)));
        result += term;
        ++n;
    }
    return result;
}

fraction fraction::arccos(
        fraction const &epsilon) const
{
    if (this->abs() > fraction(1))
    {
        throw std::domain_error("arccos(x) requires |x| <= 1");
    }
    fraction pi_half = fraction(15708, 10000);  // Примерное π/2 ≈ 1.5708
    return pi_half - this->arcsin(epsilon);
}

fraction fraction::arctg(
        fraction const &epsilon) const
{
    fraction result = *this;
    if (result > 1)
    {
        throw std::runtime_error("the row will not converge at x > 1");
    }

    if (result == 1)
    {
        fraction frac_of1_5(1, 5);
        fraction frac_of1_239(1, 239);
        return fraction(4) * (frac_of1_5.arctg(epsilon) - frac_of1_239.arctg(epsilon));
    }

    fraction term = result;
    fraction x = term;
    bigint n = 1;

    while (term.abs() > epsilon)
    {
        term = fraction(-term * x * x * fraction(2 * n - 1) / fraction(2 * n + 1));
        result += term;
        ++n;
    }
    return result;
}

fraction fraction::arcctg(
        fraction const &epsilon) const
{
    fraction pi_half = calculate_pi(epsilon) / fraction(2);  // π/2 ≈ 1.5708
    return (pi_half - this->arctg(epsilon));
}

fraction fraction::arcsec(
        fraction const &epsilon) const
{
    return (fraction(1) / arccos(epsilon));
}

fraction fraction::arccosec(
        fraction const &epsilon) const
{
    return (fraction(1) / arcsin(epsilon));
}

fraction fraction::pow(size_t degree) const
{
    if (degree == 0)
    {
        return 1;
    }

    fraction result = 1;
    fraction x = *this;
    size_t deg = degree;

    while(deg > 0)
    {
        if (deg & 1)
        {
            result  *= x;
        }
        x *= x;
        deg >>= 1;
    }

    return result;
}

fraction fraction::root(
        size_t degree,
        fraction const &epsilon) const
{
    fraction number = *this;
    fraction x_k = (number + 1) / fraction(degree);
    fraction x_next(1, 1);
    bigint n = 1;

    while (true)
    {
        x_next = (x_k * fraction(degree - 1) + number / x_k.pow((degree - 1))) / fraction(degree);
        if (x_k - x_next < epsilon)
        {
            return x_next;
        }
        x_k = x_next;
    }

    return x_k;
}

fraction fraction::log2(
        fraction const &epsilon) const
{
    fraction x = *this;
    if (x <= 0)
    {
        throw std::invalid_argument("arg of log2 must be > 0");
    }

    if (x < 1)
    {
        return -(fraction(1) / x).log2(epsilon);
    }

    return x;
}