#ifndef _HUFFWORD_H
#define _HUFFWORD_H

#include <iostream.h>

const int MAX_BIT = sizeof(long) * 8;

class HuffWord {
public:
	    HuffWord(char c = 0x00, int n = 0) : code(c), nbit(n) { }
	    HuffWord& Code(char c) { code = c; return *this; }
	    char Code(void) const { return code; }
	    HuffWord& Length(int n) { nbit = n; return *this; }
	    int Length(void) const { return nbit; }
	    HuffWord& SetBit(char ibit, char digit);
	    int ReadBit(char ibit) const;
	    friend ostream& operator << (ostream &, const HuffWord &);
//	    friend ofstream& operator << (ofstream &, const HuffWord &);
//	    friend ifstream& operator >> (ifstream &, HuffWord &);
protected:
	    long code;
	    int nbit;
};

#endif

/*
ofstream& operator << (ofstream &wf, const HuffWord &word)
{
   wf << word.code << ' ' << word.nbit << ' ';
   return wf;
}

ifstream& operator >> (ifstream &rf, HuffWord &word)
{
   rf >> word.code >> word.nbit;
   return rf;
}
*/

