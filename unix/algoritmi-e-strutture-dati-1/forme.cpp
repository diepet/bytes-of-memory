#include <math.h>
#include <iostream.h>

enum bool { FALSE, TRUE };
enum Colori { BIANCO, ROSSO, VERDE, NERO, GIALLO, AZZURRO };

class Forme {
protected:
	      Colori colore;
	      bool visibile;
	      Forme(Colori col = BIANCO, bool vis = FALSE) : colore(col),
							     visibile(vis) { }
public:
	      virtual double Perimetro(void) const = 0;
	      virtual double Area(void) const = 0;
	      virtual Forme& Disegna(void) = 0;
	      virtual Forme& Cancella(void) = 0;
	      Forme& CambiaColore(Colori col);
};

class Triangolo : public Forme {
protected:
	      double base;
	      double altezza;
	      Triangolo(double b = 0.0, double h = 0.0,
			Colori col = BIANCO, bool vis = FALSE);
public:
	      double Area(void) const;
};

class TriRetto : public Triangolo {
protected:
	      double ipotenusa;
public:
	      TriRetto(double b = 0.0, double h = 0.0,
			Colori col = BIANCO, bool vis = FALSE);
	      double Perimetro(void) const;
	      Forme& Disegna(void);
	      Forme& Cancella(void);
};

class TriEquilatero : public Triangolo {
public:
	      TriEquilatero(double b = 0.0, Colori col = BIANCO,
			    bool vis = FALSE);
	      double Perimetro(void) const;
	      Forme& Disegna(void);
	      Forme& Cancella(void);
};

class Cerchio : public Forme {
protected:
	      double raggio;
public:
	      double Perimetro(void) const;
	      double Area(void) const;
	      Forme& Disegna(void);
	      Forme& Cancella(void);
}

void main(void)
{

}

inline Forme& Forme::CambiaColore(Colori col)
{
    colore = col;
    return *this;
}

Triangolo::Triangolo(double b, double h, Colori col, bool vis) :
		     Forme(col, vis), base(b), altezza(h)
{

}

inline double Triangolo::Area(void) const
{
    return base * altezza / 2;
}

TriRetto::TriRetto(double b, double h, Colori col, bool vis) :
		   Triangolo(b, h, col, vis), ipotenusa(sqrt(b*b+h*h))
{

}

inline double TriRetto::Perimetro(void) const
{
   return base + altezza + ipotenusa;
}

Forme& TriRetto::Disegna(void)
{
    cout << "Triangolo retto disegnato -> base : " << base << " altezza : "
	 << altezza << " colore : " << colore << endl;
    visibile = TRUE;
    return *this;
}

Forme& TriRetto::Cancella(void)
{
    cout << "Triangolo retto cancellato -> base : " << base << " altezza : "
	 << altezza << " colore : " << colore << endl;
    visibile = FALSE;
    return *this;
}

TriEquilatero::TriEquilatero(double b, Colori col, bool vis) :
			     Triangolo(b, sqrt(b*b - (b/2*b/2)), col, vis)
{

}

inline double TriEquilatero::Perimetro(void) const
{
   return base * 3;
}

Forme& TriEquilatero::Disegna(void)
{
    cout << "Triangolo Equilatero disegnato -> base : " << base << " altezza : "
	 << altezza << " colore : " << colore << endl;
    visibile = TRUE;
    return *this;
}

Forme& TriEquilatero::Cancella(void)
{
    cout << "Triangolo Equilatero cancellato -> base : " << base << " altezza : "
	 << altezza << " colore : " << colore << endl;
    visibile = FALSE;
    return *this;
}