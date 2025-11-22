/*
   Ascii Ver 1.1
   Realizzato da Diego Pettisani - 1995
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define X 27
#define Y 9

char *menu[] = {"    Programma Ascii      ",
		"Inserimento Carattere    ",
		"Inserimento Codice Ascii ",
		"Lista codici ascii       ",
		"Uscita                   ", };

void ins_char();
void ins_code();
void let_code();

main()
{
 char sw,c;
 int y;

 y=10;
 while (1)
  {
   textcolor(7);
   textbackground(0);
   clrscr ();
   for (c=0; c<5; c++)
    {
     gotoxy (X, Y+c);
     cprintf ("%s",menu[c]);
    }
   gotoxy(27,y);
   textcolor(0);
   textbackground(7);
   cprintf("%s",menu[y-9]);
   sw = getch();
   if(sw == 27) { textbackground(0); textcolor(7); clrscr(); exit(0); }
   if(sw == 0)
    {
     sw = getch();
     if(sw == 72)
      {
       y--;
       if (y < 10)   y = 13;
      }
     if(sw == 80)
      {
       y ++;
       if(y > 13)    y = 10;
      }
    }
   if(sw == 13)
    {
     textbackground(0);
     textcolor(7);
     switch (y)
      {
	  case 10: ins_char ();
		   break;
	  case 11: ins_code ();
		   break;
	  case 12: let_code ();
		   break;
	  case 13: textbackground(0);
		   textcolor(7);
		   clrscr ();
		   exit (0);
		   break;
      }
    }
  }
}

void ins_char()
 {
  char ch;

  clrscr();
  printf("\n\n\nBatti un tasto");
  ch = getch();
  if (ch == 0)
   {
    ch = getch();
    printf("\n\nE' un tasto speciale, il codice ascii Š 0%d\a",ch);
    getch();
    return;
   }
  printf("\n\nIl codice ascii Š %d",ch);
  getch();
 }

void ins_code()
 {
  int code;
  char buffer[10];

  clrscr();
  printf("\n\n\nInserisci il numero del codice ascii:");
  code = atoi( gets(buffer) );
  if(code > 255 || code == 0)
     printf("\nIl carattere non esiste\a");
  else
     printf("\nIl carattere Š %c",code);
  getch();
 }

void let_code()
 {
  int i;

  clrscr();
  for (i=1; i<=6; i++)  printf (" %-3d  %-c ",i,i);
  for (i=14; i<=25; i++)  printf (" %-3d  %-c ",i,i);
  for (i=28; i<=255; i++)  printf (" %-3d  %-c ",i,i);
  getch();
 }