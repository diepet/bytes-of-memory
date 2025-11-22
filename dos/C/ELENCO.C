#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

void ins_record();      /* procedura per l' inserimento di record     */
void del_record();      /* procedura per la cancellazione di record   */
void modif_record();    /* procedura per la modificazione di record   */
void let_natural();     /* procedura per la stampa in modo naturale   */
void let_ordin();       /* procedura per la stampa in modo ordinato   */

FILE *fn, *fi;
char nome[20];
int i;
int index;
int ne;

main()
 {
  while(1)
   {
    int sw;

    clrscr();
    gotoxy(30,9);
    printf("   PROGRAMMA ELENCO   ");
    gotoxy(30,10);
    printf("1.INSERIMENTO NOME    ");
    gotoxy(30,11);
    printf("2.CANCELLA NOME       ");
    gotoxy(30,12);
    printf("3.MODIFICA RECORD     ");
    gotoxy(30,13);
    printf("4.LETTURA SEQUENZIALE ");
    gotoxy(30,14);
    printf("5.LETTURA ORDINATA    ");
    gotoxy(30,15);
    printf("6.USCITA              ");
    sw = getch();
    switch (sw)
     {
	  case '1': ins_record();
		    break;
	  case '2': del_record();
		    break;
	  case '3': modif_record();
		    break;
	  case '4': let_natural;
		    break;
	  case '5': let_ordin;
		    break;
	  case '6': exit(0);
		    break;
     }
   }
 }

void ins_record()
 {
  char string[20];

  fn = fopen("ELENCO.DAT","rb+");
  if(fn == NULL) fopen("ELENCO.DAT","wb+");
  fi = fopen("ELENCO.IDX","rb+");
  if(fi == NULL) fopen("ELENCO.IDX","wb+");

  printf("\n\nInserisci il nome:");
  gets(string);


 }

void del_record()
 {


 }

void modif_record()
 {


 }

void let_natural()
 {


 }

void let_ordin()
 {


 }