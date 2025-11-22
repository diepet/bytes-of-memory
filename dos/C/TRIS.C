/*
   TRIS Ver 1.0
   Realizzato da Diego Pettisani - 1995
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>

void campo();
void control(int *);

int player,vett[10];
int i;
int gdriver = DETECT, gmode, errorcode;  /* variabili per grafica */

main()
 {
   int end,ok,ctrl;
   char next;
   unsigned char n;

  errorcode = registerbgidriver(EGAVGA_driver); /* registrazione driver */
  if (errorcode < 0)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

   initgraph(&gdriver, &gmode, "graphic");    /* inizializzazione grafica */
   errorcode = graphresult();
   if (errorcode != grOk)
   {
      printf("Graphics error: %s\n", grapherrormsg(errorcode));
      printf("Press any key to halt:");
      getch();
      exit(1);
   }

  campo();

  while(1)
   {
    ok = 0;
    n = getch();

    if(n == 27)  { closegraph(); exit(0); }      // uscita dal gioco

    n = n - 48;
    if((n > 6) && (n < 10))
     {
      n = n - 6;
      if(player == 1 && vett[n] == 0)
       {
	circle(135 + (90*n), 145, 40);
	vett[n] = 1;
	ok = 1;
       }
      if(player == 2 && vett[n] == 0)
       {
	moveto(135 + (90*n), 145);
	lineto(135 + (90*n) + 35, 110);
	moveto(135 + (90*n), 145);
	lineto(135 + (90*n) - 35, 110);
	moveto(135 + (90*n), 145);
	lineto(135 + (90*n) + 35, 180);
	moveto(135 + (90*n), 145);
	lineto(135 + (90*n) - 35, 180);
	vett[n] = 2;
	ok = 1;
       }
      n = 345;
     }
    if((n > 3) && (n < 7))
     {
      if(player == 1 && vett[n] == 0)
       {
	circle(135 + (90*(n-3)), 235, 40);
	vett[n] = 1;
	ok = 1;
       }
      if(player == 2 && vett[n] == 0)
       {
	moveto(135 + (90*(n-3)), 235);
	lineto(135 + (90*(n-3)) + 35, 200);
	moveto(135 + (90*(n-3)), 235);
	lineto(135 + (90*(n-3)) - 35, 200);
	moveto(135 + (90*(n-3)), 235);
	lineto(135 + (90*(n-3)) + 35, 270);
	moveto(135 + (90*(n-3)), 235);
	lineto(135 + (90*(n-3)) - 35, 270);
	vett[n] = 2;
	ok = 1;
       }
      n = 345;
     }
    if((n > 0) && (n < 4))
     {
      n = n + 6;
      if(player == 1 && vett[n] == 0)
       {
	circle(135 + (90*(n-6)), 325, 40);
	vett[n] = 1;
	ok = 1;
       }
      if(player == 2 && vett[n] == 0)
       {
	moveto(135 + (90*(n-6)), 325);
	lineto(135 + (90*(n-6)) + 35, 290);
	moveto(135 + (90*(n-6)), 325);
	lineto(135 + (90*(n-6)) - 35, 290);
	moveto(135 + (90*(n-6)), 325);
	lineto(135 + (90*(n-6)) + 35, 360);
	moveto(135 + (90*(n-6)), 325);
	lineto(135 + (90*(n-6)) - 35, 360);
	vett[n] = 2;
	ok = 1;
       }
      n = 345;
     }
    if(ok == 1)
     {
      if(player == 1)
	player = 2;
      else
	player = 1;
     }

    end = 0;
    control(&end);
    if(end == 1)
     {
      moveto(260,400);
      outtext("Hai fatto Tris");
      moveto(265,415);
      outtext("Premi <invio>");
      printf("\a");
      next = 213;
      while(next != 13)
       next = getch();
      campo();
     }

    ctrl = 0;
    for(i=1; i<=9; i++)
     if(vett[i] > 0) ctrl ++;
    if(ctrl == 9)
     {
      moveto(270,400);
      outtext("Fine partita");
      moveto(267,415);
      outtext("Premi <invio>");
      next = 213;
      while(next != 13)
       next = getch();
      campo();
     }
   }
}

void campo()
 {
  initgraph(&gdriver, &gmode, "");

  for(i=1; i<=9; i++)
    vett[i] = 0;

//  rectangle(180,100,450,370);
  line(270,100,270,370);   // prima linea verticale
  line(360,100,360,370);   // seconda linea verticale
  line(180,190,450,190);   // prima linea orizzontale
  line(180,280,450,280);   // seconda linea orizzontale

  player = 1;
 }

void control(int *tris)
 {
  if(vett[1] == vett[2] && vett[2] == vett[3])
    if(vett[1] > 0 && vett[2] > 0 && vett[3] > 0)
      *tris = 1;
  if(vett[4] == vett[5] && vett[5] == vett[6])
    if(vett[4] > 0 && vett[5] > 0 && vett[6] > 0)
      *tris = 1;
  if(vett[7] == vett[8] && vett[8] == vett[9])
    if(vett[7] > 0 && vett[8] > 0 && vett[9] > 0)
      *tris = 1;
  if(vett[1] == vett[4] && vett[4] == vett[7])
    if(vett[1] > 0 && vett[4] > 0 && vett[7] > 0)
      *tris = 1;
  if(vett[2] == vett[5] && vett[5] == vett[8])
    if(vett[2] > 0 && vett[5] > 0 && vett[8] > 0)
      *tris = 1;
  if(vett[3] == vett[6] && vett[6] == vett[9])
    if(vett[3] > 0 && vett[6] > 0 && vett[9] > 0)
      *tris = 1;
  if(vett[1] == vett[5] && vett[5] == vett[9])
    if(vett[1] > 0 && vett[5] > 0 && vett[9] > 0)
      *tris = 1;
  if(vett[3] == vett[5] && vett[5] == vett[7])
    if(vett[3] > 0 && vett[5] > 0 && vett[7] > 0)
      *tris = 1;
 }