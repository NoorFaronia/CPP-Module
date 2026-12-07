#include "Fixed.hpp"



#include "Fixed.hpp"
#include <iostream>
#include <cmath>

int tests = 0;
int passed = 0;

void check(const char *name, bool result)
{
    tests++;
    if (result)
    {
        passed++;
        std::cout << "[PASS] " << name << std::endl;
    }
    else
        std::cout << "[FAIL] " << name << std::endl;
}

void checkNear(const char *name, float actual, float expected)
{
    check(name, std::fabs(actual - expected) < 0.001f);
}

int main()
{
    std::cout << "\n========== CONSTRUCTORS ==========\n";

    Fixed zero;
    Fixed integer(42);
    Fixed decimal(42.5f);
    Fixed negative(-10);
    Fixed copy(decimal);

    checkNear("Default constructor", zero.toFloat(), 0);
    checkNear("Int constructor", integer.toFloat(), 42);
    checkNear("Float constructor", decimal.toFloat(), 42.5f);
    checkNear("Negative constructor", negative.toFloat(), -10);
    checkNear("Copy constructor", copy.toFloat(), 42.5f);

    std::cout << "\n========== ASSIGNMENT ==========\n";

    Fixed assigned;
    assigned = integer;

    checkNear("Copy assignment", assigned.toFloat(), 42);

    std::cout << "\n========== RAW BITS ==========\n";

    Fixed raw;
    raw.setRawBits(1280);

    check("setRawBits / getRawBits", raw.getRawBits() == 1280);
    checkNear("RawBits to Float", raw.toFloat(), 5.0f);

    std::cout << "\n========== CONVERSIONS ==========\n";

    Fixed positive(12.75f);
    Fixed negativeFloat(-12.75f);

    check("toInt positive", positive.toInt() == 12);
    check("toInt negative", negativeFloat.toInt() == -12);

    std::cout << "\n========== COMPARISON OPERATORS ==========\n";

    Fixed a(10);
    Fixed b(20);
    Fixed equal(10);

    check("operator >", b > a);
    check("operator <", a < b);
    check("operator >=", b >= a);
    check("operator <= ", a <= b);
    check("operator ==", a == equal);
    check("operator !=", a != b);

    check("Greater equal same values", a >= equal);
    check("Less equal same values", a <= equal);
    check("Greater false case", !(a > b));
    check("Less false case", !(b < a));
    check("Equality false case", !(a == b));
    check("Inequality false case", !(a != equal));

    std::cout << "\n========== ARITHMETIC OPERATORS ==========\n";

    Fixed x(10);
    Fixed y(2);

    checkNear("Addition", (x + y).toFloat(), 12);
    checkNear("Subtraction", (x - y).toFloat(), 8);
    checkNear("Multiplication", (x * y).toFloat(), 20);
    checkNear("Division", (x / y).toFloat(), 5);

    std::cout << "\n========== NEGATIVE ARITHMETIC ==========\n";

    Fixed n1(-10);
    Fixed n2(2);

    checkNear("Negative addition", (n1 + n2).toFloat(), -8);
    checkNear("Negative subtraction", (n1 - n2).toFloat(), -12);
    checkNear("Negative multiplication", (n1 * n2).toFloat(), -20);
    checkNear("Negative division", (n1 / n2).toFloat(), -5);

    std::cout << "\n========== FRACTIONAL ARITHMETIC ==========\n";

    Fixed f1(5.5f);
    Fixed f2(2.5f);

    checkNear("Fraction addition", (f1 + f2).toFloat(), 8);
    checkNear("Fraction subtraction", (f1 - f2).toFloat(), 3);
    checkNear("Fraction multiplication", (f1 * f2).toFloat(), 13.75f);
    checkNear("Fraction division", (f1 / f2).toFloat(), 2.2f);

    std::cout << "\n========== INCREMENT OPERATORS ==========\n";

    Fixed inc(1);

    checkNear("Initial value", inc.toFloat(), 1);

    checkNear("Pre-increment return", (++inc).toFloat(),
        1 + 1.0f / 256);

    checkNear("Post-increment return", (inc++).toFloat(),
        1 + 1.0f / 256);

    checkNear("Post-increment stored value", inc.toFloat(),
        1 + 2.0f / 256);

    std::cout << "\n========== DECREMENT OPERATORS ==========\n";

    Fixed dec(1);

    checkNear("Pre-decrement return", (--dec).toFloat(),
        1 - 1.0f / 256);

    checkNear("Post-decrement return", (dec--).toFloat(),
        1 - 1.0f / 256);

    checkNear("Post-decrement stored value", dec.toFloat(),
        1 - 2.0f / 256);

    std::cout << "\n========== MIN / MAX ==========\n";

    Fixed m1(10);
    Fixed m2(20);

    check("min non-const", &Fixed::min(m1, m2) == &m1);
    check("max non-const", &Fixed::max(m1, m2) == &m2);

    const Fixed cm1(10);
    const Fixed cm2(20);

    check("min const", &Fixed::min(cm1, cm2) == &cm1);
    check("max const", &Fixed::max(cm1, cm2) == &cm2);

    check("min equal values", &Fixed::min(m1, equal) == &m1);
    check("max equal values", &Fixed::max(m1, equal) == &m1);

    std::cout << "\n========== HARD CASES ==========\n";

    Fixed small(1.0f / 256.0f);
    Fixed smallNegative(-1.0f / 256.0f);

    checkNear("Smallest positive step", small.toFloat(), 1.0f / 256);
    checkNear("Smallest negative step", smallNegative.toFloat(), -1.0f / 256);

    Fixed big(1000);
    Fixed smallValue(0.5f);

    checkNear("Large value addition",
        (big + smallValue).toFloat(), 1000.5f);

    Fixed negFraction(-2.5f);

    checkNear("Negative fractional value",
        negFraction.toFloat(), -2.5f);

    std::cout << "\n========== STREAM OPERATOR ==========\n";

    std::cout << "Stream output: " << Fixed(42.5f) << std::endl;


std::cout << "\n========== ADVANCED EDGE CASES ==========\n";

// 1. Self assignment
Fixed self(25);
Fixed *ptr = &self;

self = *ptr;

checkNear("Self assignment", self.toFloat(), 25);

// 2. Copy assignment with negative value
Fixed source(-15.5f);
Fixed destination;
destination = source;
checkNear("Negative copy assignment", destination.toFloat(), -15.5f);

// 3. Comparison between negative values
Fixed neg1(-10);
Fixed neg2(-20);

check("Negative comparison >", neg1 > neg2);
check("Negative comparison <", neg2 < neg1);

// 4. Comparison between fractions
Fixed frac1(1.25f);
Fixed frac2(1.5f);

check("Fraction comparison <", frac1 < frac2);
check("Fraction comparison >", frac2 > frac1);

// 5. Addition of two negative fractions
Fixed na(-1.5f);
Fixed nb(-2.25f);

checkNear("Negative fractions addition",
    (na + nb).toFloat(), -3.75f);

// 6. Multiplication by zero
Fixed z(0);
Fixed value(123.5f);

checkNear("Multiplication by zero",
    (z * value).toFloat(), 0);

// 7. Multiplication by one
Fixed one(1);

checkNear("Multiplication by one",
    (value * one).toFloat(), value.toFloat());

// 8. Division by one
checkNear("Division by one",
    (value / one).toFloat(), value.toFloat());

// 9. Division with negative denominator
Fixed minusTwo(-2);
Fixed ten(10);

checkNear("Negative denominator division",
    (ten / minusTwo).toFloat(), -5);

// 10. Increment from negative value
Fixed negativeIncrement(-2);

++negativeIncrement;

checkNear("Increment negative value",
    negativeIncrement.toFloat(), -2 + 1.0f / 256);

// 11. Decrement from zero
Fixed decrementZero;

--decrementZero;

checkNear("Decrement from zero",
    decrementZero.toFloat(), -1.0f / 256);

// 12. min/max with reversed order
Fixed high(100);
Fixed low(-100);

check("min reversed order",
    &Fixed::min(high, low) == &low);

check("max reversed order",
    &Fixed::max(high, low) == &high);

// 13. Const min/max with negative values
const Fixed cHigh(50);
const Fixed cLow(-50);

check("Const min negative",
    &Fixed::min(cHigh, cLow) == &cLow);

check("Const max negative",
    &Fixed::max(cHigh, cLow) == &cHigh);

// 14. Stream output
Fixed streamValue(-3.5f);

std::cout << "Negative stream output: "
    << streamValue << std::endl;


    std::cout << "\n========== FINAL RESULT ==========\n";

    std::cout << "Tests passed: " << passed << "/" << tests << std::endl;
    std::cout << "Tests failed: " << tests - passed << "/" << tests << std::endl;

    return (passed == tests ? 0 : 1);
}

/*int main( void ) 
{
    Fixed a;
    Fixed const b( Fixed( 5.05f ) * Fixed( 2 ) );
    std::cout << a << std::endl;
    std::cout << ++a << std::endl;
    std::cout << a << std::endl;
    std::cout << a++ << std::endl;
    std::cout << a << std::endl;
    std::cout << b << std::endl;
    std::cout << Fixed::max( a, b ) << std::endl;
    return 0;
}*/