/*RELAZIONE SULLE FORZE FATTA CON FUNZIONI E CHIAMATE*/




#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

void definizione()
   {
    printf("\n\n           DEFINIZIONE DI FORZA                       \n");
    printf("Il concetto di forza Š essenziale di origine filiologica e deriva");
    printf("dall' impressione soggettiva di sforzo avvertiamo tutte le volte ");
    printf("che cerchiamo di modificare lo stato di quiete o di moto di un corpo\n");
    printf("Essa Š di solito associata all'idea di contatto fisico.\n ");
    printf("");
    printf("    ");
    printf("");
    printf("  ");
    printf("  ");
    printf("     ");
    printf("  ");
    printf(" ");
    printf("                               ");
    printf("");
    printf("     ");
    printf("");

    getchar();
    printf("\a\n\nPER CONTINUARE PREMI c: ");
   }

void formula()
   {
    printf("		        ");
    printf("  ");
    printf(" ");
    printf("   ");
    printf(" ");
    printf("    ");
    printf("                                  ");
    printf("                       ");
    printf("  ");
    printf("     ");
    printf("                         ");
    printf("    ");
    printf("   ");
    printf("   ");
    printf(" ");
    printf("  ");
    printf(" ");
    printf("  ");
    printf("   ");
    printf("            ");
    printf("");
    printf("         ");
    printf("                        ");
    printf("");
    printf("");
    printf(" ");

    getchar();
    printf("\a\n\nPER CONTINUARE PREMI c: ");
  }
void calcolo()
  {


  getchar();
  printf("\a\n\nPER CONTINUARE PREMI c: ");
  }
void esempio()
  {
   printf("     ESEMPIO:\n");
   printf("Se mai consideriamo una sfera d'acciaio sopra un piano orizontale ");
   printf("molto loscio.In queste condizioni sappiamo per esperienza che,in assenza");
   printf("di qualsiasi intervento dall'esterno,la sfera rimane ferma al suo posto");
   printf("per un tempo indefinito.\n");
   printf("Ma proviamo ad esercitare su di essa una spinta con la mano,anche minima");
   printf("(lo sforzo muscolare richiesto sara' tanto piu' piccolo quando piu' il piano sara' liscio)");
   printf(",in una direzione in cui il movimento non Š impedito dalla presenza di vincoli o ostacoli");
   printf(",notiamo che la sfera si mette in moto nalla stessa direzione e nello stesso verso in cui");
   printf("Š esercitata la spinta.\n");






  getchar();
  printf("\a\n\nPER CONTINUARE PREMI c: ");
  }
void scelta()
  {
  clrscr();
  printf("SCELTA\n");
  printf("(1 = DEFINIZIONE;2 = ESEMPIO; 3 = CALCOLO; 4 = FORMULE; 5 = EXIT;) ");


  }
void main()
{
 int sw;
 char ch;

 clrscr();

 printf("\nRELAZIONE SVOLTA DA         Ciavolino Bianco Francesco\n");
 printf("SULLA FORZA IN GENERALE\n");
 printf("\a\n\nPER CONTINUARE PREMI c: ");
 sw=1;
 while(sw)
 {
  void menu();
  ch=getchar();
  switch(ch)                   /* MENU DI CHIAMATA DELLE FUNZIONI*/
  {
   case '1':clrscr();
	    definizione();
	    break;
   case '2':clrscr();
	    esempio();
	    break;
   case '3':clrscr();
	    calcolo();
	    break;
   case '4':clrscr();
	    formula();
	    break;
   case '5':sw=0;
	    break;
   case 'c':scelta();
	    break;
   }
  }
}