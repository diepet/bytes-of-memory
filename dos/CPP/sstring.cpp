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
	       char& operator [] (int i) {
		     return (i >= 0 && i < size) ? sp[i] : (error_index(), sp[size]);
	       }
	       char operator [] (int i) const {
		     return (i >= 0 && i < size) ? sp[i] : (error_index(), sp[size]);
	       }
	       string& operator += (const string& x);
	       string operator + (const string& x) const;
	       int length(void) const { return size; }
	       friend ostream& operator << (ostream& os, const string &x);
	       friend istream& operator >> (istream& is, string &x);
protected:
	       int size;
	       char *sp;

	       char error_index(void) const;
};

void main(void)
{
   string x, y;
   y = "aaa";
   x = "bbB";
   string z = x + (string) "sss";
   cout << x[3] << endl;
   cout << z << z.length() << endl;
}

string::string(const char *str)
{
   assert(str);
   size = strlen(str);
   sp = new char[size + 1];
   assert(sp);
   strcpy(sp, str);
}

string::string(const string& x) : size(x.size), sp(0)
{
   if(x.size > 0) {
     sp = new char[x.size + 1];
     assert(sp);
     strcpy(sp, x.sp);
   }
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

char string::error_index(void) const
{
   cerr << "Error : Index of a string mistaken" << endl;
   exit(-1);
   return 0;
}

ostream& operator << (ostream& os, const string &x)
{
   os << x.sp;
   return os;
}

istream& operator >> (istream& is, string &x)
{
   char buffer[256];
   is.get(buffer, 256);
   x = buffer;
   return is;
}