/*
   Questo file include delle funzioni che permettono di battere delle
   stringhe limitate.

			 Funzioni compilate da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

int getstring(char *, int);   /* funzione che memorizza una stringa limitata */
int getnumber(char *, int);   /* funzione che memorizza una stringa di numeri */
int getname(char *, int);     /* funzione che memorizza una stringa di lettere */

void main()
 {
  char string[10];

  clrscr();
  printf("Le funzioni getstring, getnumber, getname, permettono di limitare il numero dei\n");
  printf("caratteri da inserire rispettivamente di stringhe normali, numeri, e di lettere\n\n");
  printf("In questi esempi non puoi immetere stringhe maggiore di 6 caratteri");
  printf("\n\nImmetti una stringa:");
  getstring(string, 6);
  printf("La stringa scritta Š:%s", string);
  printf("\n\nImmetti una stringa di numeri:");
  getnumber(string, 6);
  printf("La stringa scritta Š:%s", string);
  printf("\n\nImmetti una stringa di lettere:");
  getname(string, 6);
  printf("La stringa scritta Š:%s", string);
  getch();
 }

int getstring(char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int curx, cury;   /* posizione iniziale cursore */

  curx = wherex();   /* memorizzazione delle coordinate x, y iniziali del */
  cury = wherey();   /* cursore e azzeramento variabile nc                */
  nc = 0;

  while(ch != 27 && ch != 13)
   {
    gotoxy(curx+nc, cury);
    ch = getch();
    if(nc == max)        /* se il cursore supera max stampa un blank */
      printf(" ");       /* altrimenti stampa il carattere           */
    else
     {
      if(ch > 31)          /* se Š battuto un carattere lo memorizza nella  */
       {                   /* stringa e incrementa la posizione del cursore */
	printf("%c", ch);
	string[nc] = ch;
	nc ++;
	if(nc > max)
	  nc --;
       }
     }

    if(ch == 8)  /* se viene premuto BACK-SPACE la posizione del cursore Š  */
     {           /* decrementata e viene cancellato il carattere precedente */
      nc --;
      if(nc < 0)
	nc ++;
      gotoxy(curx+nc, cury);
      printf("  ");
     }

    if(ch == 0)
     {
      ch = getch();
      if(ch == 75)
       {
	nc --;
	if(nc < 0)
	  nc ++;
	gotoxy(curx+nc, cury);
	printf("  ");
       }
     }
   }
  printf("\n");      /* viene aggiunto uno \0 per indicare */
  string[nc] = '\0'; /* la fine della stringa              */

  if(ch == 27)       /* se viene premuto ESC restituisce 0 */
    return 0;

  return 1;          /* restituisce 1 */
 } /* fine getstring */

int getnumber(char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int curx, cury;   /* posizione iniziale cursore */

  curx = wherex();   /* memorizzazione delle coordinate x, y iniziali del */
  cury = wherey();   /* cursore e azzeramento variabile nc                */
  nc = 0;

  while(ch != 27 && ch != 13)
   {
    gotoxy(curx+nc, cury);
    ch = getch();
    if(nc == max)        /* se il cursore supera max stampa un blank */
      printf(" ");       /* altrimenti stampa il carattere           */
    else
     {
      if(ch >= 42 && ch <= 57) /* se Š battuto un numero lo memorizza nella     */
       {                       /* stringa e incrementa la posizione del cursore */
	printf("%c", ch);
	string[nc] = ch;
	nc ++;
	if(nc > max)
	  nc --;
       }
     }

    if(ch == 8)  /* se viene premuto BACK-SPACE la posizione del cursore Š  */
     {           /* decrementata e viene cancellato il carattere precedente */
      nc --;
      if(nc < 0)
	nc ++;
      gotoxy(curx+nc, cury);
      printf("  ");
     }

    if(ch == 0)
     {
      ch = getch();
      if(ch == 75)
       {
	nc --;
	if(nc < 0)
	  nc ++;
	gotoxy(curx+nc, cury);
	printf("  ");
       }
     }
   }
  printf("\n");      /* viene aggiunto uno \0 per indicare */
  string[nc] = '\0'; /* la fine della stringa              */

  if(ch == 27)       /* se viene premuto ESC restituisce 0 */
    return 0;

  return 1;          /* restituisce 1 */
 } /* end of getnumber */

int getname(char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int curx, cury;   /* posizione iniziale cursore */

  curx = wherex();   /* memorizzazione delle coordinate x, y iniziali del */
  cury = wherey();   /* cursore e azzeramento variabile nc                */
  nc = 0;

  while(ch != 27 && ch != 13)
   {
    gotoxy(curx+nc, cury);
    ch = getch();
    if(nc == max)        /* se il cursore supera max stampa un blank */
      printf(" ");       /* altrimenti stampa il carattere           */
    else
     {
      if(ch >= 65)      /* se Š battuta una lettera lo memorizza nella     */
       {                /* stringa e incrementa la posizione del cursore   */
	printf("%c", ch);
	string[nc] = ch;
	nc ++;
	if(nc > max)
	  nc --;
       }
     }

    if(ch == 8)  /* se viene premuto BACK-SPACE la posizione del cursore Š  */
     {           /* decrementata e viene cancellato il carattere precedente */
      nc --;
      if(nc < 0)
	nc ++;
      gotoxy(curx+nc, cury);
      printf("  ");
     }

    if(ch == 0)
     {
      ch = getch();
      if(ch == 75)
       {
	nc --;
	if(nc < 0)
	  nc ++;
	gotoxy(curx+nc, cury);
	printf("  ");
       }
     }
   }
  printf("\n");      /* viene aggiunto uno \0 per indicare */
  string[nc] = '\0'; /* la fine della stringa              */

  if(ch == 27)       /* se viene premuto ESC restituisce 0 */
    return 0;

  return 1;          /* restituisce 1 */
 } /* end of getname */