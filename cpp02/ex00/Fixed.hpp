#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed
{
    private:
        int RawBits;
        static const int  fractional_bits = 8;
    public:
        Fixed();
        Fixed(const Fixed &outher);
        Fixed &operator=(const Fixed &outher);
        ~Fixed();
        int getRawBits( void ) const;
        void setRawBits( int const raw );
};

#endif