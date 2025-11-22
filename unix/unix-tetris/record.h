#ifndef _RECORD_H
#define _RECORD_H

#include <iostream.h>
#include <fstream.h>
#include "sstring.h"


const int MAX_NAME = 10;

class Record {
public:
	       Record(void) : name(), score(0) { }
	       Record(const string &n, long s) : name(n), score(s) { }
	       Record(const Record &x) : name(x.name), score(x.score) { }
	       string Name (void) const { return name; }
	       Record& Name(const string &n) { name = n; return *this; }
	       long Score(void) const { return score; }
	       Record& Score(long s) { score = s; return *this; }
	       friend ostream& operator << (ostream& os, const Record &x);
	       friend ofstream& operator << (ofstream& os, const Record &x);
	       friend ifstream& operator >> (ifstream& os, Record &x);
protected:
	       string name;
	       long score;
};

#endif