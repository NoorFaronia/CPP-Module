#include "Fixed.hpp"

Fixed::Fixed()
: RawBits (0)
{
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other)
: RawBits (other.RawBits)
{
    std::cout << "Copy constructor called" << std::endl;
}

Fixed &Fixed::operator=(const Fixed &other)
{
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other)
    {
        this->RawBits = other.RawBits;
    }
    return (*this);
}

Fixed::~Fixed()
{
    std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits( void ) const
{
    std::cout << "getRawBits member function called" << std::endl;
    return (RawBits);
}

void Fixed::setRawBits( int const raw )
{
    RawBits = raw;
}

Fixed::Fixed(const int val)
: RawBits(val * (1 << fractional_bits))
{
    std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float val)
: RawBits(static_cast<int>(roundf(val * (1 << fractional_bits))))
{
    std::cout << "Float constructor called" << std::endl;
}

float Fixed::toFloat( void ) const
{
    return (static_cast<float>(RawBits) / (1 << fractional_bits));
}

int Fixed::toInt( void ) const
{
    return (RawBits / (1 << fractional_bits));
}


std::ostream &operator<<(std::ostream &out, const Fixed &fixed)
{
    return (out << fixed.toFloat());
}

bool Fixed::operator>(Fixed const &other) const
{
    return (RawBits > other.RawBits);
}

bool Fixed::operator<(Fixed const &other) const
{
    return (RawBits < other.RawBits);
}

bool Fixed::operator>=(Fixed const &other) const
{
    return (RawBits >= other.RawBits);
}

bool Fixed::operator<=(Fixed const &other) const
{
    return (RawBits <= other.RawBits);
}

bool Fixed::operator==(Fixed const &other) const
{
    return (RawBits == other.RawBits);
}

bool Fixed::operator!=(Fixed const &other) const
{
    return (RawBits != other.RawBits);
}

Fixed Fixed::operator+(Fixed const &other) const
{
    Fixed res;
    res.setRawBits(RawBits + other.RawBits);
    return (res);
}

Fixed Fixed::operator-(Fixed const &other) const
{
    Fixed res;
    res.setRawBits(RawBits - other.RawBits);
    return (res);
}

Fixed Fixed::operator*(Fixed const &other) const
{
    Fixed res;
    res.setRawBits((static_cast<long>(RawBits) * other.RawBits) / (1 << fractional_bits));
    return (res);
}

Fixed Fixed::operator/(Fixed const &other) const
{
    Fixed res;
    res.setRawBits((static_cast<long>(RawBits) * (1 << fractional_bits)) / other.RawBits);
    return (res);
}

Fixed &Fixed::operator++()
{
    ++RawBits;
    return(*this);
}

Fixed Fixed::operator++(int)
{
    Fixed before(*this);
    ++RawBits;
    return(before);
}

Fixed &Fixed::operator--()
{
    --RawBits;
    return(*this);
}

Fixed Fixed::operator--(int)
{
    Fixed before(*this);
    --RawBits;
    return(before);
}

Fixed &Fixed::min(Fixed &a, Fixed &b)
{
    if (a.operator<(b))
        return (a);
    else if (b.operator<(a))
        return (b);
    else
        return (a);
}

Fixed const &Fixed::min(Fixed const &a, Fixed const &b)
{
    if (a.operator<(b))
        return (a);
    else if (b.operator<(a))
        return (b);
    else
        return (a);
}

Fixed &Fixed::max(Fixed &a, Fixed &b)
{
    if (a.operator>(b))
        return (a);
    else if (b.operator>(a))
        return (b);
    else
        return (a);
}

Fixed const &Fixed::max(Fixed const &a, Fixed const &b)
{
    if (a.operator>(b))
        return (a);
    else if (b.operator>(a))
        return (b);
    else
        return (a);
}