#include<stdio.h>
#include<dos.h>
#include<conio.h>

main()
 {
  int x,y,i;
  char ch;

  textmode(64);
  textcolor(0);
  clrscr();
  x=40;
  y=24;
  i=0;
  gotoxy(x,y);
  printf("*");
  while(1)
   {
    ch=getch();
    if(ch==0)
     {
      ch=getch();
      if(ch==80) y++;
      if(ch==72) y--;
      if(ch==77) x++;
      if(ch==75) x--;
     }
    if(ch==27) { textmode(C80); return(0); }
    clrscr();
    i++;
    textcolor(i);
    gotoxy(x,y);
    cprintf("*");
    textcolor(0);
   }
 }