// verificare perchŠ d… errore se l'operatore () Š inline
#include <iostream.h>
#include <assert.h>
#include <stdlib.h>
#include "mylib\qvalues.h"

class Mmatrix {
public:
	       Mmatrix() : mp(0), rows(0), columns(0) { }
	       Mmatrix(int r, int c = 1);
	       Mmatrix(int r, int c, const Qv &item);
	       Mmatrix(const Mmatrix &);
	       ~Mmatrix() { if(mp) delete [] mp; }
	       Mmatrix& InitMatrix(int r, int c);
	       Mmatrix& InitMatrix(int r, int c, const Qv &item);
	       Mmatrix& InitMatrix(const Qv &item);
	       Mmatrix& operator = (const Mmatrix &);
	       inline Qv& operator () (int r, int c);
	       inline Qv operator () (int r, int c) const;
	       int operator == (const Mmatrix &) const;
	       int operator != (const Mmatrix &) const;
	       Mmatrix operator + (const Mmatrix &b) const;
	       Mmatrix operator * (const Mmatrix &b) const;
	       friend Mmatrix operator * (const Qv &k, const Mmatrix &a);
	       friend Mmatrix operator / (const Mmatrix &a, const Qv &k);
	       int Size(void) const { return rows * columns; }
	       int Rows(void) const { return rows; }
	       int Columns(void) const { return columns; }
	       Mmatrix& Rows(int r);
	       Mmatrix& Columns(int c);
	       Mmatrix& Row(int r, const Qv &item);
	       Mmatrix& Column(int c, const Qv &item);
	       Mmatrix& RemoveRow(int r);
	       Mmatrix& RemoveColumn(int c);
	       Mmatrix& SwapRows(int r1, int r2);
	       Mmatrix& SwapColumns(int c1, int c2);
	       Mmatrix& MultiplyRow(int r, const Qv &k);
	       Mmatrix& MultiplyColumn(int c, const Qv &k);
	       Mmatrix& ReplaceRow(int r1, int r2, const Qv &k);
	       Mmatrix& ReplaceColumn(int c1, int c2, const Qv &k);
	       Mmatrix& AddRow(int r1, int r2) { return ReplaceRow(r1, r2, 1); }
	       Mmatrix& AddColumn(int c1, int c2) { return ReplaceColumn(c1, c2, 1); }
	       Mmatrix& SubtractRow(int r1, int r2) { return ReplaceRow(r1, r2, -1); }
	       Mmatrix& SubtactColumn(int c1, int c2) { return ReplaceColumn(c1, c2, -1); }
	       Mmatrix& DivideRow(int r, const Qv &k) { return MultiplyRow(r, (Qv) 1 / k); }
	       Mmatrix& DivideColumn(int c, const Qv &k) { return MultiplyColumn(c, (Qv) 1 / k); }
	       Mmatrix& Identity(void);
	       int IsIdentity(void) const;
	       Mmatrix SubMatrix(int r1, int c1, int r2, int c2) const;
	       Qv Determinant(void) const;
	       Mmatrix& Traspose(void);
	       int IsInvertible(void) const { return rows == columns && rows != 0 && Determinant() != (Qv) 0; }
	       Mmatrix& Inverse(void);
	       friend Mmatrix Inverse(const Mmatrix &m);

	       friend ostream& operator << (ostream& os, const Mmatrix &x);
protected:
	       int rows, columns;
	       Qv *mp;

	       int ErrorIndex(void) const;
	       Qv Determinant(int r1, int c1, int r2, int c2) const;
	       Qv Cofactor(int r, int c) const;
	       Mmatrix& Adjoint(void);
};


void main(void)
{
   Mmatrix a(3, 3), b(3,3);
   Qv x(3,7),y(-1,7),z(-2,7);
   a(1, 1) = 1;  a(1, 2) = 0;  a(1, 3) = 0;
   a(2, 1) = 0;  a(2, 2) = 1;  a(2, 3) = 1;
   a(3, 1) = 1;  a(3, 2) = 1;  a(3, 3) = 0;
   b = Inverse(a);
   cout << b << endl;
   cout << a.Determinant() << endl;
}

Mmatrix::Mmatrix(int r, int c) : rows(r), columns(c), mp(new Qv[r * c])
{
   assert(mp && r > 0 && c > 0);
}

Mmatrix::Mmatrix(int r, int c, const Qv &item) : rows(r), columns(c),
						 mp(new Qv[r * c])
{
   assert(mp && r > 0 && c > 0);
   int dim = r * c;
   for(int i=0; i<dim; i++) mp[i] = item;
}

Mmatrix::Mmatrix(const Mmatrix& x) : rows(x.rows), columns(x.columns),
					mp(0)
{
   if(x.rows > 0 && x.columns > 0) {
      mp = new Qv[x.rows * x.columns];
      assert(mp);
      int dim = x.rows * x.columns;
      for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   }
}

Mmatrix& Mmatrix::InitMatrix(int r, int c)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new Qv[r * c];
   assert(mp);
   rows = r;
   columns = c;
   return *this;
}

Mmatrix& Mmatrix::InitMatrix(int r, int c, const Qv &item)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new Qv[r * c];
   assert(mp);
   rows = r;
   columns = c;
   int dim = r*c;
   for(int i=0; i<dim; i++) mp[i] = item;
   return *this;
}

Mmatrix& Mmatrix::InitMatrix(const Qv &item)
{
   for(int i=0; i<rows*columns; i++)  mp[i] = item;
   return *this;
}

Mmatrix& Mmatrix::operator = (const Mmatrix &x)
{
   if(mp == x.mp) return *this;
   if(mp) delete [] mp;
   int dim = x.rows * x.columns;
   mp = new Qv[dim];
   assert(mp);
   for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   rows = x.rows;
   columns = x.columns;
   return *this;
}

Qv& Mmatrix::operator () (int r, int c)
{
   return (mp && r >= 1 && r <= rows && c >= 1 && c <= columns) ?
	   mp[(r - 1) * columns + c - 1] : (ErrorIndex(), mp[rows * columns]);
}

Qv Mmatrix::operator () (int r, int c) const
{
   return (mp && r >= 1 && r <= rows && c >= 1 && c <= columns) ?
	   mp[(r - 1) * columns + c - 1] : (ErrorIndex(), mp[rows * columns]);
}

int Mmatrix::operator == (const Mmatrix &x) const
{
   if(!mp && !x.mp) return 1;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i == dim;
   } else return 0;
}

int Mmatrix::operator != (const Mmatrix &x) const
{
   if(!mp && !x.mp) return 0;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i != dim;
   } else return 1;
}

Mmatrix Mmatrix::operator + (const Mmatrix &b) const
{
   if(rows != b.rows || columns != b.columns) {
       cerr << endl << "Error : Different Matrices addicted" << endl;
       exit(1);
   }
   Mmatrix result(b.rows, b.columns);
   int dim = rows * columns;
   for(int i=0; i<dim; i++)
      result.mp[i] = mp[i] + b.mp[i];
   return result;
}

Mmatrix Mmatrix::operator * (const Mmatrix &b) const
{
   if(columns != b.rows) {
       cerr << endl << "Error : Matrices not multiplicable" << endl;
       exit(1);
   }
   Mmatrix result(rows, b.columns, 0);
   int i, j, k;
   for(i=1; i<=rows; i++)
      for(j=1; j<=b.columns; j++)
	  for(k=1; k<=columns; k++)
	      result(i, j) += (*this)(i, k) * b(k, j);
   return result;
}

Mmatrix operator * (const Qv &k, const Mmatrix &a)
{
   Mmatrix result(a.rows, a.columns);
   int dim = a.rows * a.columns;
   for(int i=0; i<dim; i++)
      result.mp[i] = k * a.mp[i];
   return result;
}

Mmatrix operator / (const Mmatrix &a, const Qv &k)
{
   return ((Qv) 1 / k) * a;
}

Mmatrix& Mmatrix::Rows(int r)
{
   if(r <= 0) {
       cerr << "Error : New dimension of the Rows of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(r != rows) {
       Qv *temp = new Qv[r * columns];
       assert(temp);
       if(r < rows)
	  for(int i=0; i<r*columns; i++) temp[i] = mp[i];
       else
	  for(int i=0; i<rows*columns; i++) temp[i] = mp[i];
       rows = r;
       delete [] mp;
       mp = temp;
   }
   return *this;
}

Mmatrix& Mmatrix::Columns(int c)
{
   if(c <= 0) {
       cerr << "Error : New dimension of the Columns of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(c != columns) {
       int i, j;
       Qv *temp = new Qv[rows * c];
       assert(temp);
       int sup = (c < columns) ? c : columns;
       for(i=0; i<rows; i++)
	  for(j=0; j<sup; j++)
	     temp[i * c + j] = mp[i * columns + j];
       columns = c;
       delete [] mp;
       mp = temp;
   }
   return *this;
}

Mmatrix& Mmatrix::Row(int r, const Qv &item)
{
   if(r >= 0 && r < rows) {
      int start = r * columns, end = start + columns;
      for(int i=start; i<end; i++) mp[i] = item;
   } else {
      cerr << "Error : Matrix Row does not exist" << endl;
      exit(-1);
   }
   return *this;
}

Mmatrix& Mmatrix::Column(int c, const Qv &item)
{
   if(c >= 0 && c < columns) {
      for(int i=0; i<rows; i++) mp[i * columns + c] = item;
   } else {
      cerr << endl << "Error : Matrix Column does not exist" << endl;
      exit(1);
   }
   return *this;
}

Mmatrix& Mmatrix::RemoveRow(int r)
{
   if(r < 1 || r > rows) {
      cerr << endl << "Error : Row not removable" << endl;
      exit(1);
   }
   if(rows == 1) {
      delete [] mp;
      columns = 0;
   } else {
      Qv *temp = new Qv[(rows - 1) * columns];
      int i, j;
      for(i=0; i<r-1; i++)
	 for(j=0; j<columns; j++)
	    temp[i * columns + j] = mp[i * columns + j];
      for(i=r; i<rows; i++)
	 for(j=0; j<columns; j++)
	    temp[(i - 1) * columns + j] = mp[i * columns + j];
      delete [] mp;
      mp = temp;
   }
   rows--;
   return *this;
}

Mmatrix& Mmatrix::RemoveColumn(int c)
{
   if(c < 1 || c > columns) {
      cerr << endl << "Error : Column not removable" << endl;
      exit(1);
   }
   if(columns == 1) {
      delete [] mp;
      rows = 0;
   } else {
      Qv *temp = new Qv[rows * (columns - 1)];
      int i, j;
      for(i=0; i<rows; i++)
	 for(j=0; j<c-1; j++)
	    temp[i * (columns - 1) + j] = mp[i * columns + j];
      for(i=0; i<rows; i++)
	 for(j=c; j<columns; j++)
	    temp[i * (columns - 1) + j - 1] = mp[i * columns + j];
      delete [] mp;
      mp = temp;
   }
   columns--;
   return *this;
}

Mmatrix& Mmatrix::SwapRows(int r1, int r2)
{
   if(r1 < 1 || r1 > rows || r2 < 1 || r2 > rows) {
       cerr << endl << "Error : Rows not swapable";
       exit(1);
   }
   if(r1 != r2)
       for(int i=1; i<=columns; i++)
	     Swap(mp[(r1 - 1) * columns + (i - 1)],
		  mp[(r2 - 1) * columns + (i - 1)]);
   return *this;
}

Mmatrix& Mmatrix::SwapColumns(int c1, int c2)
{
   if(c1 < 1 || c1 > columns || c2 < 1 || c2 > columns) {
       cerr << "Error : Columns not swapable";
       exit(1);
   }
   if(c1 != c2)
       for(int i=1; i<=rows; i++)
	     Swap(mp[(i - 1) * columns + (c1 - 1)],
		  mp[(i - 1) * columns + (c2 - 1)]);
   return *this;
}

Mmatrix& Mmatrix::MultiplyRow(int r, const Qv &k)
{
   if(r < 1 || r > rows || k == (Qv) 0) {
       cerr << "Error : Row not multiplicable";
       exit(1);
   }
   for(int i=1; i<=columns; i++)
       mp[(r-1) * columns + (i-1)] *= k;
   return *this;
}

Mmatrix& Mmatrix::MultiplyColumn(int c, const Qv &k)
{
   if(c < 1 || c > columns || k == (Qv) 0) {
       cerr << "Error : Column not multiplicable";
       exit(1);
   }
   for(int i=1; i<=rows; i++)
       mp[(i-1) * columns + (c-1)] *= k;
   return *this;
}

Mmatrix& Mmatrix::ReplaceRow(int r1, int r2, const Qv &k)
{
   if(r1 < 1 || r1 > rows || r2 < 1 || r2 > rows) {
       cerr << "Error : Row not replaceble";
       exit(1);
   }
   for(int i=1; i<=columns; i++)
       mp[(r1-1) * columns + (i-1)] += k * mp[(r2-1) * columns + (i-1)];
   return *this;
}

Mmatrix& Mmatrix::ReplaceColumn(int c1, int c2, const Qv &k)
{
   if(c1 < 1 || c1 > columns || c2 < 1 || c2 > columns) {
       cerr << "Error : Column not replaceble";
       exit(1);
   }
   for(int i=1; i<=rows; i++)
       mp[(i-1) * columns + (c1-1)] += k * mp[(i-1) * columns + (c2-1)];
   return *this;
}

Mmatrix& Mmatrix::Identity(void)
{
   if(!mp || rows != columns) {
       cerr << "Error : Can not be assigned the Identity Matrix" << endl;
       exit(1);
   }
   int i, j, offset = 0;
   for(i=0; i<rows; i++) {
      for(j=0; j<columns; j++)
	   mp[i * columns + j] = 0;
      mp[i * columns + offset++] = 1;
   }
   return *this;
}

int Mmatrix::IsIdentity(void) const
{
   if(!mp || rows != columns) return 0;
   int i, j, ctrl = 0, offset = 0;

   for(i=0; i<rows; i++)
      if(mp[i * columns + offset++] == (Qv) 1) ctrl++;
   if(ctrl != rows) return 0;

   for(i=0; i<rows; i++) {
	 ctrl = 0;
	 for(j=0; j<columns; j++)
	     if(mp[i * columns + j] == (Qv) 0) ctrl++;
	 if(ctrl != rows - 1) return 0;
   }

   return 1;
}

Mmatrix Mmatrix::SubMatrix(int r1, int c1, int r2, int c2) const
{
   if(r1 <= 0 || r1 > rows || c1 <= 0 || c1 > columns ||
      r2 <= 0 || r2 > rows || c2 <= 0 || c2 > columns) {
	 cerr << endl << "Error : Not exists SubMatrix" << endl;
	 exit(1);
      }

   int rr1, rc1, rr2, rc2, i, j;
   (r1 < r2) ? (rr1 = r1, rr2 = r2) : (rr1 = r2, rr2 = r1);
   (c1 < c2) ? (rc1 = c1, rc2 = c2) : (rc1 = c2, rc2 = c1);
   int nr = rr2 - rr1 + 1, nc = rc2 - rc1 + 1;
   Mmatrix sub(nr, nc);

   for(i=rr1; i<=rr2; i++)
      for(j=rc1; j<=rc2; j++)
	 sub.mp[(i - rr1) * sub.columns + j - rc1] = mp[(i - 1) * columns + j - 1];

   return sub;
}

Qv Mmatrix::Determinant(void) const
{
   if(rows != columns || rows < 1) {
      cerr << endl << "Error : Not exists Determinant" << endl;
      exit(1);
   }
   return Determinant(1, 1, rows, columns);
}

Mmatrix& Mmatrix::Traspose(void)
{
   if(rows * columns > 1) {
      Qv *temp = new Qv[rows * columns];
      int i, j;

      assert(temp);
      for(i=0; i<rows; i++)
	 for(j=0; j<columns; j++)
	    temp[j * rows + i] = mp[i * columns + j];
      delete [] mp;
      mp = temp;
      Swap(rows, columns);
   }
   return *this;
}

Mmatrix& Mmatrix::Inverse(void)
{
   if(rows != columns || rows == 0) {
      cerr << endl << "Error : Impossible inverse the Matrix" << endl;
      exit(1);
   }

   Qv det = Determinant();
   if(det == (Qv) 0) {
      cerr << endl << "Error : Matrix not invertible" << endl;
      exit(1);
   }
   Mmatrix B = (*this);
   B.Adjoint();

   return (*this) = B / det;
}

Mmatrix Inverse(const Mmatrix &m)
{
   Mmatrix temp = m;
   temp.Inverse();
   return temp;
}

ostream& operator << (ostream& os, const Mmatrix &x)
{
   int i, j;
   os << endl;
   for(i=0; i<x.rows; i++) {
       for(j=0; j<x.columns; j++)
	  os << x.mp[i * x.columns + j] << ' ';
       os << endl;
   }
   return os;
}

int Mmatrix::ErrorIndex(void) const
{
   cerr << "Error : Indexes of a Matrix mistaken" << endl;
   exit(-1);
   return 0;
}

Qv Mmatrix::Determinant(int r1, int c1, int r2, int c2) const
{
   int n = r2 - r1 + 1;
   Qv det = 0;
   Mmatrix temp;
   if(n == 2) return (*this)(r1, c1) * (*this)(r2, c2) -
		     (*this)(r2, c1) * (*this)(r1, c2);
   else if(n == 1) return (*this)(r1, c1);
   else {
      for(int i=1; i<=n; i++) {
	 temp = *this;
	 temp.RemoveRow(i);
	 temp.RemoveColumn(r1);
	 det += (Qv) ( (i % 2) ? 1 : -1 ) * (*this)(r1 + i - 1, c1) *
		temp.Determinant();
      }
   }
   return det;
}

Qv Mmatrix::Cofactor(int r, int c) const
{
   Mmatrix temp = (*this);
   temp.RemoveRow(r);
   temp.RemoveColumn(c);
   return (Qv) temp.Determinant();
}

Mmatrix& Mmatrix::Adjoint(void)
{
   if(rows == 1) { mp[0] = 1; return *this; }
   Mmatrix temp = (*this);
   int i, j;
   Traspose();
   for(i=1; i<=rows; i++) {
      for(j=1; j<=columns; j++)
	 temp(i, j) = (Qv) ((i + j) % 2 ? -1 : 1) * Cofactor(i, j);
   }
   return (*this) = temp;
}