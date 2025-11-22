#include<stdio.h>
#include<conio.h>

main()
 {
  int i;
  clrscr();
  printf("\n\n\n     ");
  for(i=0;i<16;i++)
   {
    textcolor(i);
    cprintf("%4d",i);
   }
  printf("\n     ");
  for(i=0;i<16;i++)
   {
    textcolor(i);
    cprintf("%4c",i+65);
   }
  printf("\n     ");
  for(i=0;i<16;i++)
   {
    textcolor(i);
    cprintf("%4c",i+97);
   }

  printf("\n\n\n     ");
  for(i=128;i<144;i++)
   {
    textcolor(i);
    cprintf("%4d",i);
   }
  printf("\n     ");
  for(i=0;i<16;i++)
   {
    textcolor(i+128);
    cprintf("%4c",i+65);
   }
  printf("\n     ");
  for(i=0;i<16;i++)
   {
    textcolor(i+128);
    cprintf("%4c",i+97);
   }

  getch();
 }