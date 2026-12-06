#include "Fixed.hpp"

Fixed::Fixed()
: RawBits (0)
{
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &outher)
: RawBits (outher.RawBits)
{
    std::cout << "Copy constructor called" << std::endl;
}

Fixed &Fixed::operator=(const Fixed &outher)
{
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &outher)
    {
        this->RawBits = outher.RawBits;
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
{
    RawBits = val << fractional_bits;
}

Fixed::Fixed(const float val)
{
    RawBits = roundf((1 << fractional_bits) * val);
}

float Fixed::toFloat( void ) const
{
    return (static_cast<float>(RawBits) / (1 << fractional_bits));
}

int Fixed::toInt( void ) const
{
    return (RawBits >> fractional_bits);
}


std::ostream &operator<<(std::ostream &out, const Fixed &fixed)
{
    return (out << fixed.toFloat());
}