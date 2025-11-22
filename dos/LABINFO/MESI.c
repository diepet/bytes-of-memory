# include <stdio.h>
# include <conio.h>
# include <stdlib.h>

char *NomeMese(int mese);

main()
{
   int n;
   char buffer[10];

   printf("Inserisci il numero di un mese : ");
   n = atoi(gets(buffer));
   printf("Il mese è %s", NomeMese(n));
}

char *NomeMese(int mese)
{
   switch(mese)
   {
       case 1 : return("Gennaio");
       case 2 : return("Febbraio");
       case 3 : return("Marzo");
       case 4 : return("Aprile");
       case 5 : return("Maggio");
       case 6 : return("Giugno");
       case 7 : return("Luglio");
       case 8 : return("Agosto");
       case 9 : return("Settembre");
       case 10 : return("Ottobre");
       case 11 : return("Novembre");
       case 12 : return("Dicembre");
       default : return("mese non valido");
   }
}