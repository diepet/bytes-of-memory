#include <iostream.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

enum bool { FALSE, TRUE };

class Video {
private:
	      short altezza;
	      short larghezza;
	      char *video;
	      char *cursore;
public:
	      Video(short colonne = 80, short righe = 24, char sfondo = ' ');
	      ~Video(void);
	      friend ostream& operator << (ostream& os, Video& s);
	      void visualizza(void) const;
	      short dammiAltezza(void);
	      short dammiLarghezza(void);
	      Video& origine(void);
	      Video& muovi(int x, int y);
	      char dammi(void) const;
	      char dammi(int x, int y) const;
	      Video& su(void);
	      Video& giu(void);
	      Video& avanti(void);
	      Video& indietro(void);
	      short riga(void) const;
	      short colonna(void) const;
	      Video& assegna(char c);
	      Video& assegna(char *s);
	      Video& ridimensiona(short colonne, short righe, char sfondo = ' ');
	      Video& avantiParola(char sfondo = ' ');
	      Video& indietroParola(char sfondo = ' ');
private:
	      void verificaEstremi(int x, int y) const;
};

void main(void)
{
   Video x(20, 10, '+');
   x.muovi(2, 2).assegna("sed").muovi(5, 5).assegna("tre");
   x.indietroParola('+').assegna('c');
   cout << endl << x ;
}

Video::Video(short colonne, short righe, char sfondo)
{
   int dim = colonne*righe;
   char *ptr = new char[dim];
   assert(ptr != 0);
   altezza = righe;
   larghezza = colonne;
   cursore = video = ptr;
   for(int i = 0; i < dim; i++) ptr[i] = sfondo;
}

Video::~Video(void)
{
   delete video;
}

ostream& operator << (ostream& os, Video& s)
{
   int i, j;
   for(i=0; i<s.altezza; i++) {
       for(j=0; j<s.larghezza; j++) {
	  os << s.video[i * s.larghezza + j];
       }
       os << endl;
   }
   return os;
}

void Video::visualizza(void) const
{
   int i, j;
   for(i=0; i<altezza; i++) {
       for(j=0; j<larghezza; j++) {
	  cout << video[i * larghezza + j];
       }
       cout << endl;
   }
}

short Video::dammiAltezza(void)
{
   return altezza;
}

short Video::dammiLarghezza(void)
{
   return larghezza;
}

Video& Video::origine(void)
{
   cursore = video;
   return *this;
}

Video& Video::muovi(int x, int y)
{
   verificaEstremi(x, y);
   int riga = (y-1) * larghezza;
   cursore = video + riga + x - 1;
   return *this;
}

inline char Video::dammi(void) const
{
   return *cursore;
}

char Video::dammi(int x, int y) const
{
   verificaEstremi(x, y);
   int riga = (y-1) * larghezza;
   return *(video + riga + x - 1);
}

Video& Video::su(void)
{
   if(riga() != 1) cursore -= larghezza;
   return *this;
}

Video& Video::giu(void)
{
   if(riga() != altezza) cursore += larghezza;
   return *this;
}


Video& Video::avanti(void)
{
   if((cursore - video + 1) == (larghezza * altezza))
      cursore = video;
   else
      cursore++;
   return *this;
}

Video& Video::indietro(void)
{
   if(cursore == video)
      cursore = video + (altezza * larghezza - 1);
   else
      cursore--;
   return *this;
}

short Video::riga(void) const
{
   return (cursore - video) / larghezza + 1;
}

short Video::colonna(void) const
{
   return (cursore - video) % larghezza + 1;
}

Video& Video::assegna(char c)
{
   *cursore = c;
   return *this;
}

Video& Video::assegna(char *s)
{
   int len = strlen(s);
   int spazio = (altezza * larghezza) - (cursore - video);
   if(spazio < len) {
      cerr << "Errore : stringa troncata" << endl;
      len = spazio;
   }
   for(int i=0; i<len; i++) cursore[i] = s[i];
   return *this;
}

Video& Video::ridimensiona(short colonne, short righe, char sfondo)
{
   int i, j;
   Video *pv = new Video(colonne, righe, sfondo);
   assert(pv != 0);
   if(video) {
       for(i=0; i<righe && i<altezza; i++)
	  for(j=0; j<colonne && j<larghezza; j++)
	     pv->video[i * colonne + j] = video[i * larghezza + j];
       delete video;
   }
   *this = *pv;
   delete pv;
   return *this;
}

Video& Video::avantiParola(char sfondo)
{
   int dim = larghezza * altezza;

   for(int i = 0; i<dim; i++) {
      avanti();
      if(*cursore == sfondo) break;
   }
   for(int j = i+1; j<dim; j++) {
      avanti();
      if(*cursore != sfondo) break;
   }
   return *this;
}

Video& Video::indietroParola(char sfondo)
{
   int dim = larghezza * altezza;

   indietro();
   // se il cursore si trova in una parola va all'inizio di essa
   if(*cursore != sfondo) {
      for(int i = 1; i<dim; i++) {
	 indietro();
	 if(*cursore == sfondo) break;
      }
   // altrimenta cerca la parola precedente e posiziona il cursore all'inizio
   } else {
      for(int i = 1; i<dim; i++) {
	 indietro();
	 if(*cursore != sfondo) break;
      }
      for(int j = i+1; j<dim; j++) {
	 indietro();
	 if(*cursore == sfondo) break;
      }
   }
   avanti();
   return *this;
}

void Video::verificaEstremi(int x, int y) const
{
   if ((x < 1) || (x > larghezza) || (y < 1) || (y > altezza)) {
      cerr << endl << "Coordinate errate" << endl;
      exit(1);
   }
}