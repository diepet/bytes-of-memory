/*
   Il programma sceglie continuamente numeri casuali da 1 a 20, visualizzando
   sullo schermo quante volte viene scelto. Il programma si fermer… quando
   un numero verra scelto per la millessima volta.

					 Realizzato da Diego Pettisani - 1995
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main()
{
  int i, k, a, vett[21], y1[21], y2[21];

  for(i=0; i<21; i++)  vett[i] = 0;

  for(i=0; i<21; i++)  y1[i] = 14;

  for(i=0; i<21; i++)  y2[i] = i+4;

  clrscr ();
  printf("\n\n\n\n");
  printf("1000´							               1=\n");
  printf(" 900´							               2=\n");
  printf(" 800´							               3=\n");
  printf(" 700´							               4=\n");
  printf(" 600´							               5=\n");
  printf(" 500´						         	       6=\n");
  printf(" 400´							               7=\n");
  printf(" 300´							               8=\n");
  printf(" 200´						            	       9=\n");
  printf(" 100´                                                                 10=\n");
  printf("   ÄÅÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄ   11=\n");
  printf("  0    1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20    12=\n");
  printf("                                                                      13=\n");
  printf("                                                                      14=\n");
  printf(" 								      15=\n");
  printf(" 								      16=\n");
  printf(" 								      17=\n");
  printf(" 								      18=\n");
  printf(" 								      19=\n");
  printf(" 								      20=\n");
  gotoxy(1, 25);
  printf(" Premi un tasto per interrompere ed uscire");

  randomize ();
  while (vett[a] != 1000)
   {
    a = rand()%20 + 1;
    gotoxy (1, 20);
    printf("%d ", a);

    vett[a] ++;

    textcolor((a%15) + 1);
    gotoxy (74, y2[a]);
    cprintf("%d     ", vett[a]);

    for(i=1; i<11; i++)
     {
      if(vett[a] == i*100)
       {
	textcolor((a%15) + 1);
	gotoxy(3*a+5, y1[a]);
	cprintf("Û");
	y1[a] --;
       }
     }
    if(kbhit()) { gotoxy (1, 1); exit (0); }  /* interrupt signal */
   }
 textcolor(7);
 getch();
 clrscr();
}