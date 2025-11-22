#include <iostream.h>
#include <assert.h>

#ifndef bool
typedef int bool;
const int FALSE = 0;
const int TRUE = 1;
#endif

template <class T> inline T Max(const T &x, const T &y) { return (x > y) ? x : y; }
template <class T> inline void Swap(T &x, T &y) { T t = x; x = y; y = t; }
template <class T> inline T Abs(const T &x) { return (x >= 0) ? x : (x*-1); }
long MCD(long a, long b);
long PowN(long base, unsigned int esp);

class Qv {
public:
	   Qv(long n = 0, long d = 1) : num(n), den(d) { Simplify(); }
	   Qv(const Qv &x) : num(x.num), den(x.den) { }
	   operator long double (void) { return (long double) num / den; }
	   operator double (void) { return (double) num / den; }
	   operator float (void) { return (float) num / den; }
	   operator long (void) { return num / den; }
	   operator unsigned long (void) { return num / den; }
	   operator int (void) { return num / den; }
	   operator short (void) { return num / den; }
	   operator unsigned char (void) { return num / den; }
	   operator char (void) { return num / den; }
	   Qv& operator = (const Qv &x);
	   bool operator ! (void) const { return !num; }
	   bool operator == (const Qv &x) const;
	   bool operator != (const Qv &x) const;
	   bool operator <= (const Qv &x) const;
	   bool operator >= (const Qv &x) const;
	   bool operator < (const Qv &x) const;
	   bool operator > (const Qv &x) const;
	   Qv& operator () (long n, long d);
	   Qv operator + (const Qv &x) const;
	   Qv operator - (const Qv &x) const;
	   Qv operator * (const Qv &x) const;
	   Qv operator / (const Qv &x) const;
	   Qv& operator ++ (void);
	   Qv operator ++ (int);
	   Qv& operator -- (void);
	   Qv operator -- (int);
	   Qv& operator += (const Qv &x) { *this = *this + x; return *this; }
	   Qv& operator -= (const Qv &x) { *this = *this - x; return *this; }
	   Qv& operator *= (const Qv &x) { *this = *this * x; return *this; }
	   Qv& operator /= (const Qv &x) { *this = *this / x; return *this; }
	   Qv& Pow(int n);
	   friend Qv Pow(const Qv &base, int esp);
	   long Numerator(void) const { return num; }
	   long Denominator(void) const { return den; }
	   friend ostream& operator << (ostream& os, const Qv &x);
protected:
	   long num, den;
	   void Simplify(void);
};

void main(void)
{
   Qv a(1, 1), b;

   Qv s = a + b;
   cout << endl;
   s = Pow(a, 1);
   cout << a << endl;
   cout << b << endl;
   cout << s << endl;
}

long MCD(long a, long b)
{
   long oldr, r;
   if(a > b) Swap(a, b);
   if((r = a % b) == 0) return b;
   while(r != 0) {
     oldr = r;
     r = a % b;
     a = b;
     b = r;
   }
   return oldr;
}

long PowN(long base, unsigned int esp)
{
   if(esp == 0 || base == 1) return 1;

   int r = base;
   for(int i=1; i<esp; i++)  r *= base;
   return r;
}

Qv& Qv::operator = (const Qv & x)
{
   num = x.num;
   den = x.den;
   return *this;
}

bool Qv::operator == (const Qv &x) const
{
   return ((double) num / den) == ((double) x.num / x.den);
}

bool Qv::operator != (const Qv &x) const
{
   return ((double) num / den) != ((double) x.num / x.den);
}

bool Qv::operator <= (const Qv &x) const
{
   return ((double) num / den) <= ((double) x.num / x.den);
}

bool Qv::operator >= (const Qv &x) const
{
   return ((double) num / den) >= ((double) x.num / x.den);
}

bool Qv::operator < (const Qv &x) const
{
   return ((double) num / den) < ((double) x.num / x.den);
}

bool Qv::operator > (const Qv &x) const
{
   return ((double) num / den) > ((double) x.num / x.den);
}

Qv& Qv::operator () (long n, long d)
{
   num = n;
   den = d;
   Simplify();
   return *this;
}

Qv Qv::operator + (const Qv &x) const
{
   Qv sum;
   if(den == x.den) {
      sum.num = num + x.num;
      sum.den = den;
   } else {
      sum.den = den * x.den;
      sum.num = (sum.den / den) * num + (sum.den / x.den) * x.num;
   }
   sum.Simplify();
   return sum;
}

Qv Qv::operator - (const Qv &x) const
{
   Qv sub;
   if(den == x.den) {
      sub.num = num - x.num;
      sub.den = den;
   } else {
      sub.den = den * x.den;
      sub.num = (sub.den / den) * num - (sub.den / x.den) * x.num;
   }
   sub.Simplify();
   return sub;
}

Qv Qv::operator * (const Qv &x) const
{
   Qv p(num * x.num, den * x.den);
   return p;
}

Qv Qv::operator / (const Qv &x) const
{
   Qv q(num * x.den, den * x.num);
   return q;
}

Qv& Qv::operator ++ (void)
{
   num += den;
   return *this;
}

Qv Qv::operator ++ (int)
{
   Qv temp = *this;
   num += den;
   return temp;
}

Qv& Qv::operator -- (void)
{
   num -= den;
   return *this;
}

Qv Qv::operator -- (int)
{
   Qv temp = *this;
   num -= den;
   return temp;
}

Qv& Qv::Pow(int n)
{
   if(n < 0) {
      n *= -1;
      if(num != 0) Swap(den, num);
      Simplify();
   }
   num = PowN(num, n);
   den = PowN(den, n);
   return *this;
}

Qv Pow(const Qv &base, int esp)
{
   Qv r(base.num, base.den);
   if(esp < 0) {
      esp *= -1;
      if(r.num != 0) Swap(r.den, r.num);
      r.Simplify();
   }
   r.num = PowN(r.num, esp);
   r.den = PowN(r.den, esp);
   return r;
}

ostream& operator << (ostream& os, const Qv &x)
{
   if(x.den == 1)  os << x.num;
   else os << x.num << '/' << x.den;
   return os;
}

void Qv::Simplify(void)
{
   assert(den != 0);
   if(den < 0) { num *= -1; den *= -1; }
   long s = MCD(Abs(num), Abs(den));
   num /= s;
   den /= s;
}
