#include "IRC.hpp"

IRC::IRC()
{
}

IRC::~IRC()
{
}

IRC::IRC(const IRC& input)
{
    *this = input;
}

IRC& IRC::operator=( const IRC& input )
{
    if (this != &input)
    {
    }
    return (*this);
}