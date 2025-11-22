/*
   POKER Ver 1.0
   Realizzato da Diego Pettisani - 1995
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

void presentazione();
void scala_reale(int *);
void scala(int *);
void poker(int *);
void color(int *);
void full(int *);
void tris(int *);
void double_cop(int *);
void coppia(int *);

int i,j;   /* indici */
int ctrl;  /* variabile di controllo */

struct mazzo  /* struttura carta */
 {
  int num;
  char seme;
 };

struct mazzo mycart[6];   /* carte del giocatore */

main()     /* start of main */
 {
  struct mazzo carta[33]; /* carte del gioco */
  struct mazzo mazzo[33]; /* mazzo del gioco */
  int n;                /* variabile usata per preparazione carte */
  int r;                /* memorizza dati random */
  signed int punt,tot;  /* puntata,totale soldi */
  int out;
  unsigned char x;      /* variabile char usata come intera per scelta carte */
  int change[6],end;    /* variabili usate per la scelta carte */
  int swapn,swaps;      /* variabili di scambio per ordinare carte */
  int Ok,stop;          /* variabili per il riconoscimento delle carte */
  char simb;            /* simbolo per numero di alcune carte */
  char buffer[30];      /* vettore di buffer */
  char *win[] = {"                  ",
		 "Scala Reale   X 50",
		 "Poker         X 10",
		 "Full          X 8",
		 "Colore        X 5 ",
		 "Scala         X 3 ",
		 "Tris          X 2 ",
		 "Doppia Coppia X 1 ",
		 "Coppia        X 0 " };

  for (i=1; i<=4; i++)  carta[i].num = 1;  /* preparazione mazzo carte */
  n = 7;
  ctrl = 0;
  for(i=5; i<=32; i++)
   {
    carta[i].num = n;
    ctrl ++;
    if (ctrl == 4) { ctrl = 0; n ++; }
   }
  n = 3;
  for(i=1; i<=32; i++)
   {
    carta[i].seme = n;
    n ++;
    if (n == 7) n = 3;
   }

  presentazione();     /* call a presentazione */

  tot = 50;    /* totale soldi iniziali */

while(tot > 0) {   /* start of while */

  for(i=1; i<=5; i++) change[i] = 0;    /* azzeramento vettore change */

  clrscr();                             /* preparazione schermo */
  gotoxy(51,25);
  printf("Se desideri uscire punta 0 $");
  gotoxy(50,12);
  printf("Totale soldi:%d $    ",tot);
  textcolor(10);
  gotoxy(35,17);
  cprintf("Vincite");
  for(i=1; i<=4; i++)
   {
    textcolor(i);
    gotoxy(14, i+18);
    cprintf("%s", win[i]);
   }
  gotoxy(14,21);                  /* correzione errore  */
  textcolor(3);                   /*   stampa del       */
  cprintf("Full          X 8");   /*   linguaggio       */
  gotoxy(14,22);                  /* correzione errore  */
  textcolor(4);                   /*   stampa del       */
  cprintf("Colore        X 5");   /*   linguaggio       */
  for(i=5; i<=8; i++)
   {
    textcolor(i);
    gotoxy(44,i+14);
    cprintf("%s", win[i]);
   }

  randomize();               /* preparazione mazzo */
  for(i=1; i<=32; i++)
   {
    ctrl = 0;
    while(ctrl != 1)
     {
      ctrl = 1;
      r = (rand()%32) + 1;
      mazzo[i].num = carta[r].num;
      mazzo[i].seme = carta[r].seme;
      for(j=i-1; j>=1; j--)
	if(mazzo[i].num == mazzo[j].num &&
	   mazzo[i].seme == mazzo[j].seme)
	  ctrl = 0;
     }
   }

  for(i=1; i<=5; i++)          /* estrazione carte */
   {
    mycart[i].num = mazzo[i].num;
    mycart[i].seme = mazzo[i].seme;
   }

   for(i=1; i<=5; i++)          /* ordinamento carte estratte */
    {
     for(j=i; j<=5; j++)
      {
       if(mycart[i].num > mycart[j].num)
	{
	 swapn = mycart[j].num;
	 swaps = mycart[j].seme;
	 mycart[j].num = mycart[i].num;
	 mycart[j].seme = mycart[i].seme;
	 mycart[i].num = swapn;
	 mycart[i].seme = swaps;
	}
      }
    }

  for(i=1; i<=5; i++)       /* stampa carte estratte */
   {
    if(mycart[i].seme == 3 || mycart[i].seme == 4) textcolor(4);
     else
      textcolor(1);
    if(mycart[i].num == 10)
     {
      gotoxy(i*12,3);
      printf("ÚÄÄÄÄÄ¿");
      gotoxy(i*12,4);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,5);
      printf("³ ");
      cprintf("1 0");
      printf(" ³");
      gotoxy(i*12,6);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,7);
      printf("ÀÄÄÄÄÄÙ");
     }
    else
     {
      if(mycart[i].num == 11) simb = 'J';
      if(mycart[i].num == 12) simb = 'Q';
      if(mycart[i].num == 13) simb = 'K';
      if((mycart[i].num == 1) || (mycart[i].num > 6 && mycart[i].num < 10))
	simb = mycart[i].num + 48;
      gotoxy(i*12,3);
      printf("ÚÄÄÄÄÄ¿");
      gotoxy(i*12,4);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,5);
      printf("³  ");
      cprintf("%c  ",simb);
      printf("³");
      gotoxy(i*12,6);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,7);
      printf("ÀÄÄÄÄÄÙ");
     }
   }
  for(i=1; i<=5; i++)
   {
    gotoxy((i*12) + 3, 8);
    printf("%d",i);
   }

  punt = 21345;                 /* puntata */
  while(punt > 20 || out != 1)
   {
    out = 1;
    gotoxy(1,14);
    for(i=0; i<50; i++) printf(" ");
    gotoxy(40,12);
    printf("        ");
    gotoxy(1,12);
    printf("Quanti soldi vuoi puntare ? (MAX 20 $):");
    punt = atoi( gets(buffer) );
    if(punt == 0)    /* eventuale uscita dal gioco */
     {
      printf("\nVuoi uscire dal gioco ? (S/N):\a");
      simb = getch();
      if(simb == 's' || simb == 'S')
       {
	clrscr();
	printf("Poker 1.0 By Diego Pettisani\n");
	printf("Copyright (c) 1995\n");
	return(0);
       }
      else
	out = 0;
     }
    if(punt > 20)
     {
      printf("\nDevi puntare massimo 20 $ (premi un tasto)\a");
      getch();
     }
   }

  tot = tot - punt;
  gotoxy(50,12);
  printf("Totale soldi:%d $    ",tot);
  gotoxy(32,1);
  textcolor(137);
  cprintf("Scegli le carte");

  end = 0;
  while(end != 1)         /* scelta carte */
   {
    x = getch();
    if(x == 13)
     {
      ctrl = 0;
      for(i=1; i<=5; i++)
	if(change[i] == 1)
	  ctrl ++;
      if(ctrl != 5)
	end = 1;
      else
	printf("\a");
     }
    x = x - 48;
    if(change[x] == 0)
      change[x] = 1;
    else
      change[x] = 0;
    for(i=1; i<=5; i++)
     {
      gotoxy((i*12) + 3, 8);
      if(change[i] == 0) printf("%d",i);
      if(change[i] == 1) printf("X");
     }
   }

  for(i=1; i<=5; i++)          /* estrazione carte */
   {
    if(change[i] == 1)
     {
      mycart[i].num = mazzo[i+5].num;
      mycart[i].seme = mazzo[i+5].seme;
     }
   }

  gotoxy(1,1);
  for(i=0; i<50; i++) printf(" ");

  for(i=1; i<=5; i++)          /* ordinamento carte estratte */
   {
    for(j=i; j<=5; j++)
     {
      if(mycart[i].num > mycart[j].num)
       {
	swapn = mycart[j].num;
	swaps = mycart[j].seme;
	mycart[j].num = mycart[i].num;
	mycart[j].seme = mycart[i].seme;
	mycart[i].num = swapn;
	mycart[i].seme = swaps;
       }
     }
   }

  for(i=1; i<=5; i++)           /* stampa carte estratte */
   {
    if(mycart[i].seme == 3 || mycart[i].seme == 4) textcolor(4);
     else
      textcolor(1);
    if(mycart[i].num == 10)
     {
      gotoxy(i*12,3);
      printf("ÚÄÄÄÄÄ¿");
      gotoxy(i*12,4);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,5);
      printf("³ ");
      cprintf("1 0");
      printf(" ³");
      gotoxy(i*12,6);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,7);
      printf("ÀÄÄÄÄÄÙ");
     }
    else
     {
      if(mycart[i].num == 11) simb = 'J';
      if(mycart[i].num == 12) simb = 'Q';
      if(mycart[i].num == 13) simb = 'K';
      if((mycart[i].num == 1) || (mycart[i].num > 6 && mycart[i].num < 10))
	simb = mycart[i].num + 48;
      gotoxy(i*12,3);
      printf("ÚÄÄÄÄÄ¿");
      gotoxy(i*12,4);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,5);
      printf("³  ");
      cprintf("%c  ",simb);
      printf("³");
      gotoxy(i*12,6);
      printf("³");
      cprintf("%c   %c",mycart[i].seme,mycart[i].seme);
      printf("³");
      gotoxy(i*12,7);
      printf("ÀÄÄÄÄÄÙ");
     }
   }
  for(i=1; i<=5; i++)
   {
    gotoxy((i*12) + 3, 8);
    printf("%d",i);
   }

			/* controllo carte */
  gotoxy(1,14);
  Ok = 0;
  stop = 0;
  scala_reale(&Ok);
  if(Ok == 1 && stop == 0)
   {
    textcolor(129);
    cprintf("Hai fatto Scala Reale");
    tot = tot + (punt * 50);
    stop = 1;
   }
  poker(&Ok);
  if(Ok == 1 && stop == 0)
  {
   textcolor(130);
   cprintf("Hai fatto Poker");
   tot = tot + (punt * 10);
   stop = 1;
  }
  full(&Ok);
  if(Ok == 1 && stop == 0)
  {
   textcolor(131);
   cprintf("Hai fatto Full");
   tot = tot + (punt * 8);
   stop = 1;
  }
  color(&Ok);
  if(Ok == 1 && stop == 0)
   {
    textcolor(132);
    cprintf("Hai fatto Colore");
    tot = tot + (punt * 5);
    stop = 1;
   }
  scala(&Ok);
  if(Ok == 1 && stop == 0)
   {
    textcolor(133);
    cprintf("Hai fatto Scala");
    tot = tot + (punt * 3);
    stop = 1;
   }
  tris(&Ok);
  if(Ok == 1 && stop == 0)
   {
    textcolor(134);
    cprintf("Hai fatto Tris");
    tot = tot + (punt * 2);
    stop = 1;
   }
  double_cop(&Ok);
  if(Ok == 1 && stop == 0)
   {
    textcolor(135);
    cprintf("Hai fatto Doppia Coppia");
    tot = tot + punt;
    stop = 1;
   }
  coppia(&Ok);
  if(Ok == 1 && stop == 0)
   {
    printf("Hai fatto Coppia ma non vinci nulla");
    stop = 1;
   }
  printf("\nPremi un tasto per continuare");
  gotoxy(50,12);
  printf("Totale soldi:%d $    ",tot);
  getch();  }  /* end of while */

  textcolor(132);
  gotoxy(1,16);
  cprintf("Hai perso tutto !!!\a");
  getch();
  clrscr();
 } /* end of main */

			/* presentazione */
void presentazione()
 {
  int x,y;     /* coordinate presentazione */
  char c;
  char ch[4];
  char *word = "P O K E R";

  for(i=0; i<5; i++) ch[i] = i+2;

  clrscr();
  gotoxy(35,8);
  for(i=0; i<10; i++)
   {
    textcolor(i+3);
    cprintf("%c",word[i]);
   }
  gotoxy(33,10);
  textcolor(10);
  cprintf("Versione 1.0");
  gotoxy(30,12);
  textcolor(11);
  cprintf("Copyright (c) 1995");
  gotoxy(38,14);
  textcolor(14);
  cprintf("by");
  gotoxy(32,16);
  textcolor(9);
  cprintf("Diego Pettisani");
  gotoxy(20,5);
  textcolor(4);
  cprintf("%c",ch[1]);
  gotoxy(60,5);
  textcolor(1);
  cprintf("%c",ch[4]);
  gotoxy(20,20);
  textcolor(1);
  cprintf("%c",ch[3]);
  gotoxy(60,20);
  textcolor(4);
  cprintf("%c",ch[2]);
  x = 1;
  y = 1;
  c = 3;
  while(!kbhit())
   {
    if(x < 80 && y == 1) x++;
    if(x == 80 && y <= 25) y++;
    if(x <= 80 && y == 25) x--;
    if(x == 1 && y <= 25) y--;
    gotoxy(x,y);
    c++;
    if(c == 7) c = 3;
    if(c == 3) { textcolor(4); cprintf("%c",c); }
    if(c == 4) { textcolor(1); cprintf("%c",c+1); }
    if(c == 5) { textcolor(4); cprintf("%c",c-1); }
    if(c == 6) { textcolor(1); cprintf("%c",c); }
   }
  getch();
 }
			   /* controlli carte */
void scala_reale(int *v)
 {
  ctrl = 0;
  if (mycart[1].num == 1 && mycart[2].num == 7 && mycart[3].num == 8 &&
      mycart[4].num == 9 && mycart[5].num == 10)
   {                /* controllo scala normale o reale (1-7-8-9-10) */
    for (i=1; i<=4; i++)
     {
      if(mycart[i].seme == mycart[i+1].seme)
	ctrl ++;
     }
    if(ctrl == 4)
      *v = 1;
   }

  ctrl = 0;
  if (mycart[1].num == 1 && mycart[2].num == 10 && mycart[3].num == 11 &&
      mycart[4].num == 12 && mycart[5].num == 13)
   {            /* controllo scala normale o reale (10-11-12-13-1) */
    for (i=1; i<=4; i++)
     {
      if(mycart[i].seme == mycart[i+1].seme)
	ctrl ++;
     }
    if(ctrl == 4)
      *v = 1;
   }

  ctrl = 1;            /* controllo scala reale (tutti gli altri casi) */
  for(i=2; i<=5; i++)
   {
    if(mycart[ctrl].num + 1 == mycart[i].num  &&  mycart[ctrl].seme == mycart[i].seme)
      ctrl ++;
   }
  if(ctrl == 5)
    *v = 1;
 }

void scala(int *v)
 {
		   /* controllo scala normale o reale (1-7-8-9-10) */
  if (mycart[1].num == 1 && mycart[2].num == 7 && mycart[3].num == 8 &&
      mycart[4].num == 9 && mycart[5].num == 10)
    *v = 1;

		   /* controllo scala normale o reale (10-11-12-13-1) */
  if (mycart[1].num == 1 && mycart[2].num == 10 && mycart[3].num == 11 &&
      mycart[4].num == 12 && mycart[5].num == 13)
    *v = 1;

  ctrl = 1;         /* controllo scala (tutti gli altri casi) */
  for(i=2; i<=5; i++)
   {
    if(mycart[ctrl].num + 1 == mycart[i].num )
       ctrl ++;
   }
  if(ctrl == 5)
    *v = 1;
 }

void poker(int *v)
 {
  ctrl = 0;           /* controllo poker (da 2ø a 5ø carta) */
  for(i=3; i<=5; i++)
   {
    if(mycart[2].num == mycart[i].num)
      ctrl ++;
   }
  if(ctrl == 3)
    *v = 1;
  ctrl = 0;           /* controllo poker (da 1ø a 4ø carta) */
  for(i=2; i<=4; i++)
   {
    if(mycart[1].num == mycart[i].num)
      ctrl ++;
   }
  if(ctrl == 3)
    *v = 1;
 }

void color(int *v)
 {
  ctrl = 0;		/* controllo colore */
  for(i=2; i<=5; i++)
   {
    if (mycart[1].seme == mycart[i].seme)
       ctrl ++;
   }
  if(ctrl == 4)
    *v = 1;
 }

void full(int *v)
 {
				/* controllo full */
  if((mycart[1].num == mycart[2].num && mycart[2].num == mycart[3].num &&
      mycart[4].num == mycart[5].num) || (mycart[1].num == mycart[2].num &&
      mycart[3].num == mycart[4].num && mycart[4].num == mycart[5].num))
    *v = 1;
 }

void tris(int *v)
 {
  ctrl = 0;                /* controllo tris (1ø a 3ø carta) */
  for(i=2; i<=3; i++)
   {
    if(mycart[1].num == mycart[i].num)
      ctrl ++;
   }
  if(ctrl == 2)
    *v = 1;

  ctrl = 0;                /* controllo tris (2ø a 4ø carta) */
  for(i=3; i<=4; i++)
   {
    if(mycart[2].num == mycart[i].num)
      ctrl ++;
   }
  if(ctrl == 2)
    *v = 1;

  ctrl = 0;                /* controllo tris (3ø a 5ø carta) */
  for(i=4; i<=5; i++)
   {
    if(mycart[3].num == mycart[i].num)
      ctrl ++;
   }
  if(ctrl == 2)
    *v = 1;
 }

void double_cop(int *v)    /* contollo doppia coppia */
 {
  if((mycart[1].num == mycart[2].num && mycart[3].num == mycart[4].num) ||
     (mycart[2].num == mycart[3].num && mycart[4].num == mycart[5].num) ||
     (mycart[1].num == mycart[2].num && mycart[4].num == mycart[5].num))
    *v = 1;
 }

void coppia(int *v)        /* controllo coppia */
 {
  if(mycart[1].num == mycart[2].num || mycart[2].num == mycart[3].num ||
     mycart[3].num == mycart[4].num || mycart[4].num == mycart[5].num)
    *v = 1;
 }