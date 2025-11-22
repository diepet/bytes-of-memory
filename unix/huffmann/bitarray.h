#ifndef _BITARRAY_H
#define _BITARRAY_H

#include <iostream.h>
#include <fstream.h>

typedef unsigned char uchar;
typedef unsigned int uint;

const unsigned char BYTE = sizeof(char) * 8;

inline int SizeArray(uchar len) { return (len + BYTE - 1) / BYTE; }

class BitArray {
public:
		 BitArray(void) : length(0), bap(0) { }
		 BitArray(uchar len);
		 BitArray(const BitArray &);
		 BitArray& operator = (const BitArray &);
		 int Length(void) const { return length; }
		 BitArray& ModifySize(uchar len);
		 int operator [] (uchar ibit) const;
		 int ReadBit(uchar ibit) const { return (*this)[ibit]; }
		 BitArray& SetBit(uchar ibit, uchar digit);
		 uint ReadValue(void) const { return ReadValue(0, length-1); }
		 uint ReadValue(uchar start, uchar end) const;
		 BitArray& SetValue(uint value) { return SetValue(0, length-1, value); }
		 BitArray& SetValue(uchar start, uchar end, uint value);
		 friend ostream& operator << (ostream &, const BitArray &);
		 friend ofstream& operator << (ofstream &, const BitArray &);
		 friend ifstream& operator >> (ifstream &, BitArray &);
protected:
		 uchar length;
		 uchar *bap;
};

#endif