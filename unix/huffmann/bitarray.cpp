#include <iostream.h>
#include <fstream.h>
#include <assert.h>
#include "bitarray.h"


BitArray::BitArray(uchar len) : length(len), bap(new uchar[SizeArray(length)])
{
   assert(bap);
   for(int i=0; i<SizeArray(length); i++) bap[i] = 0;
}

BitArray::BitArray(const BitArray &x) : length(x.length), bap(x.bap)
{
   if(x.bap) {
       bap = new uchar [SizeArray(length)];
       assert(bap);
       for(int i=0; i<SizeArray(length); i++) bap[i] = x.bap[i];
   }
}

BitArray& BitArray::operator = (const BitArray &x)
{
   if(bap == x.bap) return *this;
   if(bap) delete [] bap;
   length = x.length;
   if(length != 0) {
	bap = new uchar [SizeArray(length)];
	assert(bap);
	for(int i=0; i<SizeArray(length); i++) bap[i] = x.bap[i];
   } else bap = 0;
   return *this;
}

BitArray& BitArray::ModifySize(uchar len)
{
   if(len == length) return *this;

   int x = (SizeArray(length + 1) - 1) * BYTE;
   int y = SizeArray(length + 1) * BYTE - 1;

   if(bap && x <= len && len <= y) {
	if(len < length) {
	      uchar mask = ~0x00;
	      mask <<= (len - x);
	      bap[SizeArray(length) - 1] &= ~mask;
	}
	length = len;
   } else if(len) {
       uchar *buff = new uchar [SizeArray(len)];
       assert(buff);
       for(int i=0; i<SizeArray(len) && i<SizeArray(length); i++)
	  buff[i] = bap[i];
       if(i<SizeArray(len)) for( ; i<SizeArray(len); i++) buff[i] = 0;
       length = len;
       if(bap) delete [] bap;
       bap = buff;
  } else {
       delete [] bap;
       length = 0;
  }
  return *this;
}

int BitArray::operator [] (uchar ibit) const
{
   assert(ibit < length);
   uchar temp = bap[ibit / BYTE];
   temp >>= ibit % BYTE;
   return temp & 0x01;
}

BitArray& BitArray::SetBit(uchar ibit, uchar digit)
{
   assert(ibit < length);
   uchar mask = 0x01;
   mask <<= ibit % BYTE;
   if(digit % 2 == 1)
       bap[ibit / BYTE] |= mask;
   else
       bap[ibit / BYTE] &= ~mask;
   return *this;
}

uint BitArray::ReadValue(uchar start, uchar end) const
{
   assert(start < length && end < length);
   if(end < start) { uchar t = start; start = end; end = t; }
   uint value = 0;
   uint mult = 1;
   for(int i=start; i<=end; i++) {
       if(ReadBit(i))
	   value += mult;
       mult *= 2;
   }
   return value;
}

BitArray& BitArray::SetValue(uchar start, uchar end, uint value)
{
   assert(start < length && end < length);
   if(end < start) { uchar t = start; start = end; end = t; }
   uint temp;
   for(int i=start; i<=end; i++) {
	temp = value & 0x0001;
	value >>= 1;
	SetBit(i, temp);
   }
   return *this;
}

ostream& operator << (ostream &os, const BitArray &x)
{
   os << "< ";
   for(int i=x.length-1; i>=0; i--)
       os << x[i];
   os << " - " << x.Length() << " >";

   return os;
}

ofstream& operator << (ofstream &wf, const BitArray &x)
{
   wf.put(x.length);
   for(int i=0; i<SizeArray(x.length); i++) wf.put(x.bap[i]);
   return wf;
}

ifstream& operator >> (ifstream &rf, BitArray &x)
{
   uchar len = rf.get();
   x.ModifySize(len);
   for(int i=0; i<SizeArray(len); i++) x.bap[i] = rf.get();
   return rf;
}