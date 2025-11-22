#include <iostream.h>

enum Bit { zero, uno };
typedef Bit Abit[8];

void Somma(Abit x, Abit y, Abit result);

void main(void)
{
  Abit x = { uno, uno, uno, zero, zero, zero, zero, zero };
  Abit y = { zero, uno, uno, zero, zero, zero, zero, zero };
  Abit r;
  Somma(x, y, r);
  cout << "\n";
  for(int i = 7; i >=0; i--) cout << r[i];
}

void Somma(Abit x, Abit y, Abit result)
{
   int i, val;
   Bit riporto = zero;

   for(i=0; i<8; i++) {
      val = x[i] + y[i] + riporto;
      result[i] = (Bit) val % 2;
      if(val > 1) riporto = uno;
      else riporto = zero;
   }
}