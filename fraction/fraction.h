#ifndef FRACTION_FRACTION_H
#define FRACTION_FRACTION_H

#include <cmath>
#include <iostream>
#include <cstdint>
#include <vector>
#include <boost/multiprecision/cpp_int.hpp>

using bigint = boost::multiprecision::cpp_int;

class fraction final
{
private:
    bigint _numerator;
    bigint _denominator;

public:
    fraction();

    fraction(bigint const &, bigint const &);

    fraction(bigint const &);

    fraction(int);

    ~fraction();

    fraction(fraction const &);

    fraction &operator=(fraction const &);

private:
    [[nodiscard]] static bigint bigint_abs(bigint const &);

    [[nodiscard]] static bigint gcd(bigint, bigint const &);

    //[[nodiscard]] static bigint lcm(bigint, bigint);

    fraction abs() const;

    void mutual_simplicity();

public:
    fraction &operator+=(
            fraction const &);

    fraction operator+(
            fraction const &) const;

    fraction &operator-=(
            fraction const &);

    fraction operator-(
            fraction const &) const;

    fraction &operator*=(
            fraction const &);

    fraction operator*(
            fraction const &) const;

    fraction &operator/=(
            fraction const &);

    fraction operator/(
            fraction const &) const;

public:
    fraction operator-() const;

    [[nodiscard]]int sign() const;

public:

    bool operator==(
            fraction const &other) const;

    bool operator!=(
            fraction const &other) const;

public:

    bool operator>=(
            fraction const &other) const;

    bool operator>(
            fraction const &other) const;

    bool operator<=(
            fraction const &other) const;

    bool operator<(
            fraction const &other) const;

public:

    friend std::ostream &operator<<(
            std::ostream &stream,
            fraction const &obj);

    friend std::istream &operator>>(
            std::istream &stream,
            fraction &obj);


public:

    friend fraction calculate_pi(
            fraction const &epsilon);

    friend fraction calculate_e(
            fraction const &epsilon);

    [[nodiscard]]fraction sin(
            fraction const &epsilon) const;

    [[nodiscard]]fraction cos(
            fraction const &epsilon) const;

    [[nodiscard]]fraction N_Bernoulli_number() const;

    [[nodiscard]]fraction tg(
            fraction const &epsilon) const;

    [[nodiscard]]fraction ctg(
            fraction const &epsilon) const;

    [[nodiscard]]fraction sec(
            fraction const &epsilon) const;

    [[nodiscard]]fraction cosec(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arcsin(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arccos(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arctg(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arcctg(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arcsec(
            fraction const &epsilon) const;

    [[nodiscard]]fraction arccosec(
            fraction const &epsilon) const;

public:

    [[nodiscard]]fraction pow(
            size_t degree) const;

public:

    fraction root(
            size_t degree,
            fraction const &epsilon) const;

public:

    fraction log2(
            fraction const &epsilon) const;

    fraction ln(
            fraction const &epsilon) const;

    fraction lg(
            fraction const &epsilon) const;

};


#endif //FRACTION_FRACTION_H
