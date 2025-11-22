#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>

main()
 {
  char *filename[] = { "Bold.chr",
		       "Euro.chr",
		       "Goth.chr",
		       "Lcom.chr",
		       "Litt.chr",
		       "Modn.chr",
		       "Sans.chr",
		       "Scri.chr",
		       "Simp.chr",
		       "Thin.chr",
		       "Trip.chr",
		       "Tscr.chr" };
  char *fontname[] = { "Bold",
		       "Euro",
		       "Goth",
		       "Lcom",
		       "Litt",
		       "Modn",
		       "Sans",
		       "Scri",
		       "Simp",
		       "Thin",
		       "Trip",
		       "Tscr" };
  char *fname[] = { "DEFAULT font",
		    "TRIPLEX font",
		    "SMALL font",
		    "SANS SERIF font",
		    "GOTHIC font"
		  };
  int gdriver = DETECT, gmode, errorcode;  /* variabili per grafica */
  int style;
  int i;

  initgraph(&gdriver, &gmode, "graphic");    /* inizializzazione grafica */
  errorcode = graphresult();
   if (errorcode != grOk)
    {
     printf("Graphics error: %s\n", grapherrormsg(errorcode));
     printf("Press any key to halt:");
     getch();
     exit(1);
    }

  for(i=0; i<12; i++)
   {
    settextstyle(installuserfont(filename[i]), 0, 1);
    outtextxy(0, i*40, fontname[i]);
   }
  gotoxy(12,10);
  printf("Size 5");
  settextstyle(installuserfont("litt.chr"), 0, 5);
  outtextxy(95, 160, "Litt");
  settextstyle(installuserfont("modn.chr"), 0, 5);
  outtextxy(95, 200, "Modn");
  settextstyle(installuserfont("thin.chr"), 0, 5);
  outtextxy(95, 360, "Thin");
  for(i=0; i<=4; i++)
   {
    settextstyle(i, 0, 1);
    outtextxy(300, i*45, fname[i]);
    gotoxy(35,i*3+1);
    printf("%d",i);
   }
  getch();
  closegraph();
 }