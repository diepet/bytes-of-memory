#ifndef _SSTRING_H
#define _SSTRING_H

#include <iostream.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>

class string {
public:
	       string() : sp(0), size(0) { }
	       string(const char *);
	       string(const string &);
	       ~string() { if(sp) delete [] sp; }
	       operator char* () { return sp; }
	       string& operator = (const string &);
	       int operator == (const string &) const;
	       int operator != (const string &) const;
	       int operator <= (const string &) const;
	       int operator >= (const string &) const;
	       int operator < (const string &) const;
	       int operator > (const string &) const;
	       char& operator [] (int i);
	       char operator [] (int i) const;
	       string& operator += (const string& x);
	       string operator + (const string& x) const;
	       int length(void) const { return size; }
	       friend ostream& operator << (ostream& os, const string &x);
protected:
	       unsigned int size;
	       char *sp;

	       void verify(int i) const;
};



string::string(const char *str)
{
   assert(str);
   size = strlen(str);
   sp = new char[size + 1];
   assert(sp);
   strcpy(sp, str);
}

string::string(const string& x) : size(x.size), sp(new char[x.size + 1])
{
   assert(sp);
   strcpy(sp, x.sp);
}

string& string::operator = (const string &x)
{
   if(sp == x.sp) return *this;
   if(sp) delete [] sp;
   sp = new char[x.size + 1];
   assert(sp);
   strcpy(sp, x.sp);
   size = x.size;
   return *this;
}

int string::operator == (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) == 0;
   else return 0;
}

int string::operator != (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) != 0;
   else return 1;
}

int string::operator <= (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) <= 0;
   else return !sp && x.sp;
}

int string::operator >= (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) >= 0;
   else return sp && !x.sp;
}

int string::operator < (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) < 0;
   else return !sp && x.sp;
}

int string::operator > (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) > 0;
   else return sp && !x.sp;
}

char& string::operator [] (int i)
{
   verify(i);
   return sp[i];
}

char string::operator [] (int i) const
{
   verify(i);
   return sp[i];
}

string& string::operator += (const string& x)
{
   if(sp && x.sp) {
       char *temp = new char[size + x.size + 1];
       assert(temp);
       strcpy(temp, sp);
       strcat(temp, x.sp);
       delete [] sp;
       sp = temp;
       size += x.size;
   } else if(!sp) *this = x;
   return *this;
}

string string::operator + (const string& x) const
{
   string sum;
   if(sp && x.sp) {
       char *temp = new char[size + x.size + 1];
       assert(temp);
       strcpy(temp, sp);
       strcat(temp, x.sp);
       sum = temp;
       delete [] temp;
   } else if(!sp && x.sp) sum = x;
   else if(sp && !x.sp) sum = *this;
   return sum;
}

void string::verify(int i) const
{
   if(i >= size) {
      cerr << "Errore di indicizzazione di un oggetto stringa" << endl;
      exit(-1);
   }
}

ostream& operator << (ostream& os, const string &x)
{
   os << x.sp;
   return os;
}

#endif