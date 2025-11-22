/*
   CHECK Ver 1.0
   Realizzato da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <dir.h>

#define WINDIR "\\WINDOWS\\*.*"
#define SYSDIR "\\WINDOWS\\SYSTEM\\*.*"
#define WINFILE "WINDOWS.CTR"
#define SYSFILE "SYSTEM.CTR"

int check(char *, FILE *);
void saving(int, int);
void menu();
void menu2();

struct FILELIST {
		  char fname[13];
		  long fsize;
		};

struct FILELIST rec;

FILE *fw, *fs;
struct FILELIST mem[250];

void main()
 {
  int done, cont;
  char ch, conf;
  long i;
  char string[40];

  printf("\nCHECK Ver 1.0 by Diego Pettisani\n");
  printf("Questo programma controlla le directory \\WINDOWS e \\WINDOWS\\SYSTEM verificando\n");
  printf("la presenza di file indesiderati inseriti durante l'installazione di programmi\n\n");

  fw = fopen(WINFILE, "rb+");
  fs = fopen(SYSFILE, "rb+");
  if((fs == NULL) || (fw == NULL))
   {
    printf("Non sono stati trovati i file di registrazione.\n");
    printf("Eseguire la registazione ora (S/N) ?\n");
    do
     {
      ch = getch();
      if(ch == 's' || ch == 'S')
       {
	saving(1, 1);
	printf("\nLe directory sono state registrate nei file WINDOWS.CTR e SYSTEM.CTR, per\n");
	printf("succesivi controlli eseguire di nuovo il programma\n");
       }
     }  while((ch != 's') && (ch != 'S') && (ch != 'n') && (ch != 'N'));
    fclose(fw);
    fclose(fs);
    exit(0);
   }

  printf("Controllo directory \\WINDOWS...\n");
  cont = check(WINDIR, fw);
  if(cont > 0)
   {
    printf("\nFile           Dimensione\n");
    for(i=0; i<cont; i++)
      printf("%-14s %ld\n", mem[i].fname, mem[i].fsize);
    printf("\nSono stati trovati %d nuovi file\n", cont);
    menu();
    done = 0;
    while(!done)
     {
      ch = getch();
      if(ch == 0)
       {
	ch = getch();
	if(ch == 83)
	 {
	  printf("\nSei sicuro che vuoi cancellare i file (S/N) ?\n");
	  do
	   {
	    conf = getch();
	   }  while((conf != 's') && (conf != 'S') && (conf != 'n') && (conf != 'N'));
	  if(conf == 's' || conf == 'S')
	   {
	    for(i=0; i<cont; i++)
	     {
	      sprintf(string, "\\WINDOWS\\%s", mem[i].fname);
	      remove(string);
	      done = 1;
	     }
	   }
	  else
	    menu();
	 }
       }
      if(ch == 32)
       {
	printf("\nSei sicuro che vuoi registrare i file (S/N) ?\n");
	do
	 {
	  conf = getch();
	 }  while((conf != 's') && (conf != 'S') && (conf != 'n') && (conf != 'N'));
	if(conf == 's' || conf == 'S')
	 {
	  saving(1, 0);
	  done = 1;
	 }
	else
	  menu();
       }
      if(ch == 13)
	done = 1;
      if(ch == 27)
	exit(0);
     }
   }


  printf("\nControllo directory \\WINDOWS\\SYSTEM...\n");
  cont = check(SYSDIR, fs);
  if(cont > 0)
   {
    printf("\nFile           Dimensione\n");
    for(i=0; i<cont; i++)
      printf("%-14s %ld\n", mem[i].fname, mem[i].fsize);
    printf("\nSono stati trovati %d nuovi file\n", cont);
    menu2();
    done = 0;
    while(!done)
     {
      ch = getch();
      if(ch == 0)
       {
	ch = getch();
	if(ch == 83)
	 {
	  printf("\nSei sicuro che vuoi cancellare i file (S/N) ?\n");
	  do
	   {
	    conf = getch();
	   }  while((conf != 's') && (conf != 'S') && (conf != 'n') && (conf != 'N'));
	  if(conf == 's' || conf == 'S')
	   {
	    for(i=0; i<cont; i++)
	     {
	      sprintf(string, "\\WINDOWS\\SYSTEM\\%s", mem[i].fname);
	      remove(string);
	      done = 1;
	     }
	   }
	  else
	    menu2();
	 }
       }
      if(ch == 32)
       {
	printf("\nSei sicuro che vuoi registrare i file (S/N) ?\n");
	do
	 {
	  conf = getch();
	 }  while((conf != 's') && (conf != 'S') && (conf != 'n') && (conf != 'N'));
	if(conf == 's' || conf == 'S')
	 {
	  saving(0, 1);
	  done = 1;
	 }
	else
	  menu2();
       }
      if(ch == 13)
	done = 1;
     }
   }

  fclose(fw);
  fclose(fs);
 }

int check(char *path, FILE *fp)
 {
  struct ffblk ffblk;
  int done, found, cont;
  long i;

  cont = 0;
  done = findfirst(path, &ffblk,0);
  while(!done)
   {
    i = 0;
    found = 0;
    while(!feof(fp) && !found)
     {
      fseek(fp, i*sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      if(!feof(fp))
	if(strcmp(rec.fname, ffblk.ff_name) == 0)
	  found = 1;
      i++;
     }
    if(!found)
     {
      strcpy(mem[cont].fname, ffblk.ff_name);
      mem[cont].fsize = ffblk.ff_fsize;
      cont++;
     }
    done = findnext(&ffblk);
   }
  return(cont);
 }

void menu()
 {
  printf("\nScegliere un opzione:\n");
  printf("CANC. Cancella i nuovi file trovati\n");
  printf("SPAZIO. Registra i nuovi file\n");
  printf("INVIO. Continua con il controllo\n");
  printf("ESC. Esci dal programma\n");
 }

void menu2()
 {
  printf("\nScegliere un opzione:\n");
  printf("CANC. Cancella i nuovi file trovati\n");
  printf("SPAZIO. Registra i nuovi file\n");
  printf("INVIO. Fine controllo\n");
 }

void saving(int wf, int sf)
 {
  struct ffblk ffblk;
  int done;
  long i;

  if(wf)
   {
    fw = fopen(WINFILE, "wb+");
    printf("Registazione directory \\WINDOWS...\n");
    done = findfirst(WINDIR, &ffblk,0);
    i = 0;
    while (!done)
     {
      strcpy(rec.fname, ffblk.ff_name);
      rec.fsize = ffblk.ff_fsize;
      fseek(fw, i*sizeof(FILELIST), 0);
      fwrite(&rec, sizeof(FILELIST), 1, fw);
      done = findnext(&ffblk);
      i++;
     }
   }

  if(sf)
   {
    fs = fopen(SYSFILE, "wb+");
    printf("Registazione directory \\WINDOWS\\SYSTEM...\n");
    done = findfirst(SYSDIR, &ffblk,0);
    i = 0;
    while (!done)
     {
      strcpy(rec.fname, ffblk.ff_name);
      rec.fsize = ffblk.ff_fsize;
      fseek(fs, i*sizeof(FILELIST), 0);
      fwrite(&rec, sizeof(FILELIST), 1, fs);
      done = findnext(&ffblk);
      i++;
     }
   }
 }