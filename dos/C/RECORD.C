#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

main()
{
 struct record
  {
   char Nome[20];
   char ctrl;
  };
 FILE *fp;
 int i,j;
 int a,add,addr,pos;
 struct record sh;
 add=0;

 clrscr ();
 printf ("Inserisci una stringa:");
 gets (sh.Nome);
 for (i=0; i<strlen(sh.Nome); i++)
  {
   a = sh.Nome[i] - 65;
   add += a;
  }
 addr = (add % 100) + 1;
 printf("\nL'indirizzo Š %d",addr);
 fp = fopen("RECORD.DAT","rb+");
   if (fp == NULL)
     fp = fopen("RECORD.DAT","wb+");
 pos = addr * sizeof(sh);
 fseek (fp, pos, 0);
 fread (&sh, sizeof(sh), 1, fp);
 if (sh.ctrl != '')
  {
   sh.ctrl = '';
   fseek (fp, pos, 0);
   fwrite(&sh, sizeof(sh), 1, fp);
   printf ("\nIl dato non esiste ed Š stato scritto");
  }
 else
  printf("\nL'indirizzo Š gi… occupato");
 getch();
}