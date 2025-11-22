#include <iostream.h>
#include <assert.h>
#include <stdlib.h>

template <class T>
class Matrix {
public:
	       Matrix() : mp(0), rows(0), columns(0) { }
	       Matrix(int r, int c = 1);
	       Matrix(int r, int c, const T &item);
	       Matrix(const Matrix<T> &);
	       ~Matrix() { if(mp) delete [] mp; }
	       Matrix<T>& InitMatrix(int r, int c);
	       Matrix<T>& InitMatrix(int r, int c, const T &item);
	       Matrix<T>& InitMatrix(const T &item);
	       Matrix<T>& operator = (const Matrix<T> &);
	       T& operator () (int r, int c);
	       T operator () (int r, int c) const;
	       int operator == (const Matrix<T> &) const;
	       int operator != (const Matrix<T> &) const;
	       int Size(void) const { return rows * columns; }
	       int Rows(void) const { return rows; }
	       int Columns(void) const { return columns; }
	       Matrix<T>& Rows(int r);
	       Matrix<T>& Columns(int c);
	       Matrix<T>& Row(int r, const T &item);
	       Matrix<T>& Column(int c, const T &item);
	       friend ostream& operator << (ostream& os, const Matrix<T> &x);
protected:
	       int rows, columns;
	       T *mp;

	       int ErrorIndex(void) const;
};

template <class T>
class Mmatrix : public Matrix<T> {
public:
	       Mmatrix() : Matrix<T>() { }
	       Mmatrix(int r, int c = 1) : Matrix<T>(r, c) { }
	       Mmatrix(int r, int c, const T &item) : Matrix<T>(r, c, item) { }
	       Mmatrix(const Mmatrix<T> &m) : Matrix<T>(m) { }
	       T& operator () (int r, int c);
	       T operator () (int r, int c) const;
	       Mmatrix<T> operator + (const Mmatrix<T> &b) const;
	       Mmatrix<T> operator * (const Mmatrix<T> &b) const;
	       friend Mmatrix<T> operator * (const T &k, const Mmatrix<T> &a);
	       Mmatrix<T>& Identity(void);
	       int IsIdentity(void) const;
};

void main(void)
{
   Mmatrix<double> a(6, 6, 5), b;
   a(2, 2) = 3;
   a.Identity();
   cout << a << endl;
   cout << a.IsIdentity() << endl;
   a(2, 5) = 1;
   cout << a << endl;
   cout << a.IsIdentity() << endl;
}

template <class T>
Matrix<T>::Matrix(int r, int c) : rows(r), columns(c), mp(new T[r * c])
{
   assert(mp && r > 0 && c > 0);
}

template <class T>
Matrix<T>::Matrix(int r, int c, const T &item) : rows(r), columns(c),
						 mp(new T[r * c])
{
   assert(mp && r > 0 && c > 0);
   int dim = r * c;
   for(int i=0; i<dim; i++) mp[i] = item;
}

template <class T>
Matrix<T>::Matrix(const Matrix<T>& x) : rows(x.rows), columns(x.columns),
					mp(0)
{
   if(x.rows > 0 && x.columns > 0) {
      mp = new T[x.rows * x.columns];
      assert(mp);
      int dim = x.rows * x.columns;
      for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   }
}

template <class T>
Matrix<T>& Matrix<T>::InitMatrix(int r, int c)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new T[r * c];
   assert(mp);
   rows = r;
   columns = c;
   return *this;
}

template <class T>
Matrix<T>& Matrix<T>::InitMatrix(int r, int c, const T &item)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new T[r * c];
   assert(mp);
   rows = r;
   columns = c;
   int dim = r*c;
   for(int i=0; i<dim; i++) mp[i] = item;
   return *this;
}

template <class T>
Matrix<T>& Matrix<T>::InitMatrix(const T &item)
{
   for(int i=0; i<rows*columns; i++)  mp[i] = item;
   return *this;
}

template <class T>
Matrix<T>& Matrix<T>::operator = (const Matrix<T> &x)
{
   if(mp == x.mp) return *this;
   if(mp) delete [] mp;
   int dim = x.rows * x.columns;
   mp = new T[dim];
   assert(mp);
   for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   rows = x.rows;
   columns = x.columns;
   return *this;
}

template <class T>
inline T& Matrix<T>::operator () (int r, int c)
{
   return (mp && r >= 0 && r < rows && c >= 0 && c < columns) ?
	   mp[r * columns + c] : (ErrorIndex(), mp[rows * columns]);
}

template <class T>
inline T Matrix<T>::operator () (int r, int c) const
{
   return (mp && r >= 0 && r < rows && c >= 0 && c < columns) ?
	   mp[r * columns + c] : (ErrorIndex(), mp[rows * columns]);
}

template <class T>
int Matrix<T>::operator == (const Matrix<T> &x) const
{
   if(!mp && !x.mp) return 1;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i == dim;
   } else return 0;
}

template <class T>
int Matrix<T>::operator != (const Matrix<T> &x) const
{
   if(!mp && !x.mp) return 0;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i != dim;
   } else return 1;
}

template <class T>
Matrix<T>& Matrix<T>::Rows(int r)
{
   if(r <= 0) {
       cerr << "Error : New dimension of the Rows of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(r != rows) {
       T *temp = new T[r * columns];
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

template <class T>
Matrix<T>& Matrix<T>::Columns(int c)
{
   if(c <= 0) {
       cerr << "Error : New dimension of the Columns of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(c != columns) {
       int i, j;
       T *temp = new T[rows * c];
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

template <class T>
Matrix<T>& Matrix<T>::Row(int r, const T &item)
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

template <class T>
Matrix<T>& Matrix<T>::Column(int c, const T &item)
{
   if(c >= 0 && c < columns) {
      for(int i=0; i<rows; i++) mp[i * columns + c] = item;
   } else {
      cerr << "Error : Matrix Column does not exist" << endl;
      exit(-1);
   }
   return *this;
}

template <class T>
ostream& operator << (ostream& os, const Matrix<T> &x)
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

template <class T>
int Matrix<T>::ErrorIndex(void) const
{
   cerr << "Error : Indexes of a Matrix mistaken" << endl;
   exit(-1);
   return 0;
}

template <class T>
inline T& Mmatrix<T>::operator () (int r, int c)
{
   return (mp && r >= 1 && r <= rows && c >= 1 && c <= columns) ?
	   mp[(r - 1) * columns + c - 1] : (ErrorIndex(), mp[rows * columns]);
}

template <class T>
inline T Mmatrix<T>::operator () (int r, int c) const
{
   return (mp && r >= 1 && r <= rows && c >= 1 && c <= columns) ?
	   mp[(r - 1) * columns + c - 1] : (ErrorIndex(), mp[rows * columns]);
}

template <class T>
Mmatrix<T> Mmatrix<T>::operator + (const Mmatrix<T> &b) const
{
   if(rows != b.rows || columns != b.columns) {
       cout << endl << "Error : Different Matrices addicted" << endl;
       exit(1);
   }
   Mmatrix<T> result(b.rows, b.columns);
   int dim = rows * columns;
   for(int i=0; i<dim; i++)
      result.mp[i] = mp[i] + b.mp[i];
   return result;
}

template <class T>
Mmatrix<T> Mmatrix<T>::operator * (const Mmatrix<T> &b) const
{
   if(columns != b.rows) {
       cout << endl << "Error : Matrices not multiplicable" << endl;
       exit(1);
   }
   Mmatrix<T> result(rows, b.columns, 0);
   int i, j, k;
   for(i=1; i<=rows; i++)
      for(j=1; j<=b.columns; j++)
	  for(k=1; k<=columns; k++)
	      result(i, j) += (*this)(i, k) * b(k, j);
   return result;
}

template <class T>
Mmatrix<T> operator * (const T &k, const Mmatrix<T> &a)
{
   Mmatrix<T> result(a.rows, a.columns);
   int dim = a.rows * a.columns;
   for(int i=0; i<dim; i++)
      result.mp[i] = k * a.mp[i];
   return result;
}

template <class T>
Mmatrix<T>& Mmatrix<T>::Identity(void)
{
   if(!mp || rows != columns) {
       cout << "Error : Can not be assigned the Identity Matrix" << endl;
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

template <class T>
int Mmatrix<T>::IsIdentity(void) const
{
   if(!mp || rows != columns) return 0;
   int i, j, ctrl = 0, offset = 0;

   for(i=0; i<rows; i++)
      if(mp[i * columns + offset++] == 1) ctrl++;
   if(ctrl != rows) return 0;

   for(i=0; i<rows; i++) {
	 ctrl = 0;
	 for(j=0; j<columns; j++)
	     if(mp[i * columns + j] == 0) ctrl++;
	 if(ctrl != rows - 1) return 0;
   }

   return 1;
}