#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>

main()
 {
  int gdriver = DETECT, gmode, errorcode;
  int userfont;
  int i;

  initgraph(&gdriver, &gmode, "graphic"); // inizializzazione grafica

  errorcode = graphresult();
  if (errorcode != grOk)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    exit(1);
   }

  userfont = installuserfont("goth.CHR");
  settextjustify(CENTER_TEXT, CENTER_TEXT);

  for(i=1; i<=10; i++)
   {
    cleardevice();
    settextstyle(userfont, HORIZ_DIR, i);
    outtextxy(320, 240, "Testing!");
    delay(50);
   }

  getch();  /* clean up */
  closegraph();
  return 0;
 }