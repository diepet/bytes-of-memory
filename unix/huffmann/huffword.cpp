#include <iostream.h>
#include "huffword.h"

HuffWord& HuffWord::SetBit(char ibit, char digit)
{
   long mask = 0x01;
   mask <<= (MAX_BIT - ibit);
   if(digit % 2 == 1)
       code |= mask;
   else
       code &= ~mask;
   return *this;
}

int HuffWord::ReadBit(char ibit) const
{
   if(ibit < 1) ibit = 1;
   else if(ibit > MAX_BIT) ibit = MAX_BIT;
   long temp = code;
   temp >>= (MAX_BIT - ibit);
   return temp & 0x0001;
}

ostream& operator << (ostream &os, const HuffWord &word)
{
   os << "< ";
   for(int i=1; i<=word.nbit; i++)
       os << word.ReadBit(i);
   os << " - " << word.nbit << " >";

   return os;
}
