#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

#define N 10
#define FILENAME "FREAD.DAT"

main()
{
 FILE *fptr;
 int tab [N];
 char message [80];
 int meslen;
 int tablen;
 int i;

 printf ("\nFREAD.CPP Ver 1.1 Copyright (c) 1994 by F. Mazzeo \n");
 printf ("Esempio di utilizzo delle funzioni fread e fwrite\n");

 tablen = N;

 printf("\n1. Scrittura dati sul file %s\n",FILENAME);

 strcpy (message,"MESSAGGIO DI PROVA");
 meslen = strlen (message);
 for (i=0; i<N; i++) tab [i] = (10 + rand() % 90);

 if ((fptr = fopen (FILENAME, "wb")) != NULL)
  {
   fwrite (&meslen, sizeof(meslen), 1, fptr);
   fwrite (message, sizeof(message[0]), meslen, fptr);
   fwrite (&tablen, sizeof(tablen), 1,fptr);
  }
  else printf ("Open file error\n\a");

 fclose (fptr);

 printf ("    Lunghezza stringa  %d\n", meslen);
 printf ("    Stringa		 %s\n", message);
 printf ("    Dimensione tabella %d\n", tablen);
 printf ("    Tabella di interi  ");
      for(i=0; i<N; i++) printf ("%u ",tab [i]);

 printf ("\n\n 2.Azzeramento valori\n");

 strcpy (message, "");
 meslen = strlen (message);
 for (i=0; i<N; i++) tab [i] = 0;
 tablen = 0;

 printf ("   Lunghezza stringa  %d\n",meslen);
 printf ("   Stringa            %s\n",message);
 printf ("   Dimensione tabella %d\n",tablen);
 printf ("   Tabella di interi  ");
      for (i=0; i<N; i++) printf ("%u ",FILENAME);

 printf ("\n\n3. Lettura dati dal file %s\n",FILENAME);

 if ((fptr = fopen (FILENAME, "rb")) != NULL)
 {
  fread (&meslen, sizeof(meslen), 1, fptr);
  fread (message, sizeof(message[0]), meslen, fptr);
  fread (&tablen, sizeof(tablen), 1, fptr);
  fread (tab, sizeof(tab[0]), tablen, fptr);
 }
 else printf ("Open file error\n\a");

 fclose (fptr);

 message [meslen] = NULL;

 printf ("   Lunghezza stringa  %d\n",meslen);
 printf ("   Stringa            %s\n",message);
 printf ("   Dimensione tabella %d\n",tablen);
 printf ("   Tabella di interi  ");
     for (i=0; i<N; i++) printf ("%u ", tab [i]);

 printf("\n");
}  /* program_end */