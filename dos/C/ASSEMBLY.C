#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

void mask();

void ric_char();

main()
 {
  char buf[10];

  while(1)
   {
    mask();
    gotoxy(1, 25);
    printf("\nQuale programma vuoi eseguire (0 per terminare):");
    switch(atoi(gets(buf)))
     {
	  case 1 : ric_char();
		   break;
	  case 0 : clrscr();
		   exit(0);
     }
   }
 }

void mask()
 {
  clrscr();
  printf("LISTA PROGRAMMI COMPILATI UTILIZZANDO L'ASSEMBLER\n");
  printf("1. Ricerca carattere in una stringa");
 }

void ric_char()
{
 char *string;
 char ch;
 int len;
 int find;

 clrscr();
 printf("Inserisci una stringa:");
 gets(string);
 printf("Batti il carattere da cercare:");
 ch = getche();
 len = strlen(string);

 asm {
	MOV SI, string
	MOV CX, len
     }
 LABEL:
 asm {
	MOV AL, [SI]
	SUB AL, ch
	JNZ FOUND
	INC SI
	LOOP LABEL
	JMP NOTFOUND
     }
 FOUND:
 asm {
	MOV find, 1
	JMP EXIT
     }
 NOTFOUND:
 asm {
	MOV find, 0
     }
 EXIT:
 if (find)
   printf("\nIl carattere si trova nella stringa");
 else
   printf("\nIl carattere non si trova nella stringa");

 getch();
}