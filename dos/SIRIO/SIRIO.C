/*
   SIRIO - GESTIONE STUDIO LEGALE
   Realizzato da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>

#define NI 11            /* numero indici */

#define FILENAME "CLIENTI.DAT"        /* nome del file archivio */

#define UP 72		/* definisce codici ascii dei tasti del cursore */
#define DOWN 80
#define PAGUP 73
#define PAGDN 81

#define COLBK 1          /* colore background */
#define COLTEXT 14       /* colore testo */
#define COLBKINP 0       /* colore background finestre di input */
#define COLTEXTINP 7     /* colore testo finestre di input */
#define COLRECCAN 4	 /* colore record cancellati nella stampa lista */

void init_info();        /* inizializza la struttura info */
void view_win();	 /* visualizza finestra principale */
void view_menu();	 /* visualizza men— */
void view_menu_case();   /* visualizza men— delle cause */
void view_mask();        /* visualizza maschera inserimento */
void messagge(char *);   /* visualizza messaggio in fondo alla schermo */
void insert();           /* inserisce record */
void view();		 /* visualizza record */
void modify();           /* modifica record */
void cancel();           /* cancella record */
void list();		 /* lista pazienti */
void print();		 /* stampa scheda del paziente */
void setbuffer();        /* copia il record nel buffer */
void setrecord();        /* copia il buffer nel record */
void clearbuffer();	 /* pulisce il buffer */
long hash(char *, long);
long getpos(FILE *);     /* restituisce la prima posizione del file */
int getstring(int, int, char *, int);  /* legge una stringa limitata */

struct RECORD {     /* struttura del record */
	       long code;  /* codice del paziente */
	       char cognome[21];  /* dati anagrafici */
	       char nome[21];
	       char indr[26];
	       char citta[22];
	       char prov[3];
	       char datan[9];
	       char luogon[22];
	       char provn[3];
	       char tel[16];
	       char note1[60];
	       char note2[60];
	      };
struct RECORD rec;         /* dichiarazione rec */

/* struttura contenente le informazioni per la stampa sul video */
struct INFO {
	     char string[18];   /* nome campo */
	     int x, y;       /* coordinate per la stampa del nome del campo */
	     int len;        /* lunghezza del campo */
	    };
struct INFO info[NI];     /* dichiarazione di NI strutture INFO */

char buffer[NI][65];      /* buffer del record letto sul disco */

main()
 {
  int quit;    /* flag per l'uscita dal men— delle cause */

  textbackground(0);
  clrscr();
  init_info();
  while(1)
   {
    view_menu();
    messagge("Scegli un opzione");
    switch(getch())
       {
	  case '1' : view_mask();
		     insert();
		     break;
	  case '2' : view();
		     break;
	  case '3' : quit = 0;
		     while(!quit)
		      {
			view_menu_case();
			switch(getch())
			   {
			      case '1':
					break;
			      case '6': quit = 1;
					break;
			   }
		      }
		     break;
	  case '4' : modify();
		     break;
	  case '5' : cancel();
		     break;
	  case '6' : list();
		     break;
	  case '7' : print();
		     break;
	  case '8' : textbackground(0);
		     textcolor(7);
		     clrscr();
		     return(0);
       }
   }
 }

/* Inizializza la struttura contente le informazioni per la stampa sul */
/* video della maschera 					       */
void init_info()
 {
  strcpy(info[0].string, "Cognome:");          info[0].len = 20;  info[0].x = 4;   info[0].y = 7;
  strcpy(info[1].string, "Nome:");             info[1].len = 20;  info[1].x = 35;  info[1].y = 7;
  strcpy(info[2].string, "Indirizzo:");        info[2].len = 25;  info[2].x = 4;   info[2].y = 9;
  strcpy(info[3].string, "Citt…:");            info[3].len = 21;  info[3].x = 42;  info[3].y = 9;
  strcpy(info[4].string, "Pr:");               info[4].len = 2;   info[4].x = 71;  info[4].y = 9;
  strcpy(info[5].string, "Data di nascita:");  info[5].len = 8;   info[5].x = 4;   info[5].y = 11;
  strcpy(info[6].string, "Luogo di nascita:"); info[6].len = 21;  info[6].x = 30;  info[6].y = 11;
  strcpy(info[7].string, "Pr:");               info[7].len = 2;   info[7].x = 70;  info[7].y = 11;
  strcpy(info[8].string, "Telefono:");         info[8].len = 15;  info[8].x = 4;   info[8].y = 13;
  strcpy(info[9].string, "Annotazioni:");      info[9].len = 59;  info[9].x = 4;   info[9].y = 15;
  strcpy(info[10].string, "            ");     info[10].len = 59; info[10].x = 4;  info[10].y = 17;
 }   /* end init_info */

/* Copia in memoria il record letto dal disco */
void setbuffer()
 {
  strcpy(buffer[0], rec.cognome);
  strcpy(buffer[1], rec.nome);
  strcpy(buffer[2], rec.indr);
  strcpy(buffer[3], rec.citta);
  strcpy(buffer[4], rec.prov);
  strcpy(buffer[5], rec.datan);
  strcpy(buffer[6], rec.luogon);
  strcpy(buffer[7], rec.provn);
  strcpy(buffer[8], rec.tel);
  strcpy(buffer[9], rec.note1);
  strcpy(buffer[10], rec.note2);
 }   /* end setbuffer */

/* Copia nella struttura rec il contenuto del buffer */
void setrecord()
 {
  strcpy(rec.cognome, buffer[0]);
  strcpy(rec.nome, buffer[1]);
  strcpy(rec.indr, buffer[2]);
  strcpy(rec.citta, buffer[3]);
  strcpy(rec.prov, buffer[4]);
  strcpy(rec.datan, buffer[5]);
  strcpy(rec.luogon, buffer[6]);
  strcpy(rec.provn, buffer[7]);
  strcpy(rec.tel, buffer[8]);
  strcpy(rec.note1, buffer[9]);
  strcpy(rec.note2, buffer[10]);
 }   /* end setrecord */

/* Pulisce il buffer in memoria */
void clearbuffer()
 {
  int i;

  for(i=0; i<NI; i++)
    buffer[i][0] = '\0';
 }  /* end clearbuffer */

/* Inserimento di un record nella prima posizione libera del file archivio */
void insert()
 {
  FILE *fp;    /* puntatore a struttura file */
  long pos;    /* posizione del record */
  int i;       /* indice */
  int ctrl;    /* controllo input */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste lo crea */
   {
    fp = fopen(FILENAME, "wb+");
    clearbuffer();
    rec.code = -1;
    fwrite(&rec, sizeof(rec), 1, fp);
   }

  messagge("Inserisci i dati del nuovo cliente (ESC per uscire senza salvare)");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  for(i=0; i<NI; i++)
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     buffer[i], info[i].len);
    if(ctrl == 2 && i != 0) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = NI;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }


  pos = getpos(fp);
  rec.code = pos;
  setrecord();
  fseek(fp, pos*sizeof(rec), 0);
  fwrite(&rec, sizeof(rec), 1, fp);  /* scrittura definitiva del record */
  clearbuffer();
  fclose(fp);
 }   /* end insert */


/* Visualizza un record dell'archivio */
void view()
 {
  FILE *fp;       /* puntatore a struttura file */
  long pos;       /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */
  char string[2][21]; /* nome e cognome */
  long found[15]; /* vettore contente le posizioni dei record trovati */
  int cont;       /* conta il numero dei record trovati */
  int quit = 0;   /* flag per l'uscita dalla scelta dei nomi */
  int cur = 0;	  /* cursore della scelta dei nomi */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste */
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  string[0][0] = '\0';   /* per la funzione getstring */
  string[1][0] = '\0';

  view_win();
  for(i=0; i<2; i++)    /* visualizza campi del record */
   {
    textbackground(COLBK);
    textcolor(COLTEXT);
    gotoxy(info[i].x, info[i].y);
    cprintf("%s", info[i].string);
    textbackground(COLBKINP);
    window(info[i].x+strlen(info[i].string), info[i].y,
	   info[i].x+strlen(info[i].string)+info[i].len-1, info[i].y);
    clrscr();
    window(1, 1, 80, 25);
   }

  messagge("Inserisci il cognome e il nome del cliente da visualizzare");
  for(i=0; i<2; i++)      /* inserimento nome e cognome */
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     string[i], info[i].len);
    if(ctrl == 2 && i != 0) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = 3;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }

  pos = 0;
  cont = 0;
  while(!feof(fp))  /* ricerca del nome e memorizzazione nel vettore */
   {
    fseek(fp, pos*sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    if(!feof(fp))
     {
      if((strcmp(string[0], rec.cognome) == 0) && (strcmp(string[1], rec.nome) == 0) && (rec.code >= 0))
       {
	found[cont] = pos;
	cont ++;
       }
      pos++;
     }
   }

  if(!cont)
   {
    messagge("Il cliente richiesto non Š presente in archivio");
    getch();
    fclose(fp);
    return;
   }

  if(cont > 1)
   {
    view_win();
    messagge("Sono state trovate pi— schede. Scegliere una con i tasti cursore");
    textcolor(COLTEXT);
    textbackground(COLBK);
    gotoxy(3, 5);
    cprintf("%s %s", string[0], string[1]);
    gotoxy(3, 7);
    cprintf("Indirizzo                  Citt…                  Pr.  Data Nascita");
    window(3, 8, 78, 21);
    while(!quit)
     {
      textcolor(COLTEXTINP);
      textbackground(COLBKINP);
      clrscr();
      for(i=0; i<cont; i++)
       {
	fseek(fp, found[i]*sizeof(rec), 0);
	fread(&rec, sizeof(rec), 1, fp);
	if(rec.indr[0] == '\0')  strcpy(rec.indr, "n.d.");
	if(rec.citta[0] == '\0')  strcpy(rec.citta, "n.d.");
	if(rec.prov[0] == '\0')  strcpy(rec.prov, "nd");
	if(rec.datan[0] == '\0')  strcpy(rec.datan, "n.d.");
	if(i == cur)
	 {
	  textcolor(COLBKINP);
	  textbackground(COLTEXTINP);
	  cprintf("%-26s %-22s %-4s %-8s \r\n", rec.indr, rec.citta, rec.prov, rec.datan);
	  textcolor(COLTEXTINP);
	  textbackground(COLBKINP);
	 }
	else
	  cprintf("%-26s %-22s %-4s %-8s\r\n", rec.indr, rec.citta, rec.prov, rec.datan);
       }

      ch = getch();	/* scelta cliente */
      if(ch == 0)
       {
	ch = getch();
	switch(ch)
	 {
	    case UP   : cur--;
			if(cur < 0) cur++;
			break;
	    case DOWN : cur++;
			if(cur == cont) cur--;
			break;
	 }
       }
      if(ch == 13)
       {
	quit = 1;
	pos = found[cur];
       }
      if(ch == 27)
       {
	clearbuffer();
	fclose(fp);
	return;
       }
     }
    window(1, 1, 80, 25);
   }
  else
    pos = found[0];

  view_mask();
  messagge("Premi un tasto per continuare");
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);
  setbuffer();
  for(i=0; i<NI; i++)     /* visualizza record */
   {
    textbackground(COLBKINP);
    textcolor(COLTEXTINP);
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }
  getch();

  clearbuffer();
  fclose(fp);
 }

/* Modifica un record dell'archivio */
void modify()
 {
  FILE *fp;       /* puntatore a struttura file */
  long pos;       /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */
  char string[2][21]; /* nome e cognome */
  long found[15]; /* vettore contente le posizioni dei record trovati */
  int cont;       /* conta il numero dei record trovati */
  int quit = 0;   /* flag per l'uscita dalla scelta dei nomi */
  int cur = 0;	  /* cursore della scelta dei nomi */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste */
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  string[0][0] = '\0';   /* per la funzione getstring */
  string[1][0] = '\0';

  view_win();
  for(i=0; i<2; i++)    /* visualizza campi del record */
   {
    textbackground(COLBK);
    textcolor(COLTEXT);
    gotoxy(info[i].x, info[i].y);
    cprintf("%s", info[i].string);
    textbackground(COLBKINP);
    window(info[i].x+strlen(info[i].string), info[i].y,
	   info[i].x+strlen(info[i].string)+info[i].len-1, info[i].y);
    clrscr();
    window(1, 1, 80, 25);
   }

  messagge("Inserisci il cognome e il nome del cliente da modificare");
  for(i=0; i<2; i++)      /* inserimento nome e cognome */
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     string[i], info[i].len);
    if(ctrl == 2 && i != 0) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = 3;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }

  pos = 0;
  cont = 0;
  while(!feof(fp))  /* ricerca del nome e memorizzazione nel vettore */
   {
    fseek(fp, pos*sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    if(!feof(fp))
     {
      if((strcmp(string[0], rec.cognome) == 0) && (strcmp(string[1], rec.nome) == 0) && (rec.code >= 0))
       {
	found[cont] = pos;
	cont ++;
       }
      pos++;
     }
   }

  if(!cont)
   {
    messagge("Il cliente richiesto non Š presente in archivio");
    getch();
    fclose(fp);
    return;
   }

  if(cont > 1)
   {
    view_win();
    messagge("Sono state trovate pi— schede. Scegliere una con i tasti cursore");
    textcolor(COLTEXT);
    textbackground(COLBK);
    gotoxy(3, 5);
    cprintf("%s %s", string[0], string[1]);
    gotoxy(3, 7);
    cprintf("Indirizzo                  Citt…                  Pr.  Data Nascita");
    window(3, 8, 78, 21);
    while(!quit)
     {
      textcolor(COLTEXTINP);
      textbackground(COLBKINP);
      clrscr();
      for(i=0; i<cont; i++)
       {
	fseek(fp, found[i]*sizeof(rec), 0);
	fread(&rec, sizeof(rec), 1, fp);
	if(rec.indr[0] == '\0')  strcpy(rec.indr, "n.d.");
	if(rec.citta[0] == '\0')  strcpy(rec.citta, "n.d.");
	if(rec.prov[0] == '\0')  strcpy(rec.prov, "nd");
	if(rec.datan[0] == '\0')  strcpy(rec.datan, "n.d.");
	if(i == cur)
	 {
	  textcolor(COLBKINP);
	  textbackground(COLTEXTINP);
	  cprintf("%-26s %-22s %-4s %-8s \r\n", rec.indr, rec.citta, rec.prov, rec.datan);
	  textcolor(COLTEXTINP);
	  textbackground(COLBKINP);
	 }
	else
	  cprintf("%-26s %-22s %-4s %-8s\r\n", rec.indr, rec.citta, rec.prov, rec.datan);
       }

      ch = getch();	/* scelta cliente */
      if(ch == 0)
       {
	ch = getch();
	switch(ch)
	 {
	    case UP   : cur--;
			if(cur < 0) cur++;
			break;
	    case DOWN : cur++;
			if(cur == cont) cur--;
			break;
	 }
       }
      if(ch == 13)
       {
	quit = 1;
	pos = found[cur];
       }
      if(ch == 27)
       {
	clearbuffer();
	fclose(fp);
	return;
       }
     }
    window(1, 1, 80, 25);
   }
  else
    pos = found[0];

  view_mask();
  messagge("Modica cliente (ESC per uscire senza salvare)");
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);
  setbuffer();
  for(i=0; i<NI; i++)     /* visualizza record */
   {
    textbackground(COLBKINP);
    textcolor(COLTEXTINP);
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  for(i=0; i<NI; i++)           /* modifica record */
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     buffer[i], info[i].len);
    if(ctrl == 2 && i != 1) i -= 2;
    if(ctrl == 0) i = NI;
   }
  if(ctrl == 1)     /* scrittura del record modificato */
   {
    setrecord();
    rec.code = (int) pos;
    fseek(fp, pos*sizeof(rec), 0);
    fwrite(&rec, sizeof(rec), 1, fp);
   }

  clearbuffer();
  fclose(fp);
 }  /* end modify */

/* Cancella un record dall'archivio ponendo il codice del cliente a -1 */
void cancel()
 {
  FILE *fp;       /* puntatore a struttura file */
  long pos;       /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */
  char string[2][21]; /* nome e cognome */
  long found[15]; /* vettore contente le posizioni dei record trovati */
  int cont;       /* conta il numero dei record trovati */
  int quit = 0;   /* flag per l'uscita dalla scelta dei nomi */
  int cur = 0;	  /* cursore della scelta dei nomi */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste */
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  string[0][0] = '\0';   /* per la funzione getstring */
  string[1][0] = '\0';

  view_win();
  for(i=0; i<2; i++)    /* visualizza campi del record */
   {
    textbackground(COLBK);
    textcolor(COLTEXT);
    gotoxy(info[i].x, info[i].y);
    cprintf("%s", info[i].string);
    textbackground(COLBKINP);
    window(info[i].x+strlen(info[i].string), info[i].y,
	   info[i].x+strlen(info[i].string)+info[i].len-1, info[i].y);
    clrscr();
    window(1, 1, 80, 25);
   }

  messagge("Inserisci il cognome e il nome del cliente da cancellare");
  for(i=0; i<2; i++)      /* inserimento nome e cognome */
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     string[i], info[i].len);
    if(ctrl == 2 && i != 0) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = 3;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }

  pos = 0;
  cont = 0;
  while(!feof(fp))  /* ricerca del nome e memorizzazione nel vettore */
   {
    fseek(fp, pos*sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    if(!feof(fp))
     {
      if((strcmp(string[0], rec.cognome) == 0) && (strcmp(string[1], rec.nome) == 0) && (rec.code >= 0))
       {
	found[cont] = pos;
	cont ++;
       }
      pos++;
     }
   }

  if(!cont)
   {
    messagge("Il cliente richiesto non Š presente in archivio");
    getch();
    fclose(fp);
    return;
   }

  if(cont > 1)
   {
    view_win();
    messagge("Sono state trovate pi— schede. Scegliere una con i tasti cursore");
    textcolor(COLTEXT);
    textbackground(COLBK);
    gotoxy(3, 5);
    cprintf("%s %s", string[0], string[1]);
    gotoxy(3, 7);
    cprintf("Indirizzo                  Citt…                  Pr.  Data Nascita");
    window(3, 8, 78, 21);
    while(!quit)
     {
      textcolor(COLTEXTINP);
      textbackground(COLBKINP);
      clrscr();
      for(i=0; i<cont; i++)
       {
	fseek(fp, found[i]*sizeof(rec), 0);
	fread(&rec, sizeof(rec), 1, fp);
	if(rec.indr[0] == '\0')  strcpy(rec.indr, "n.d.");
	if(rec.citta[0] == '\0')  strcpy(rec.citta, "n.d.");
	if(rec.prov[0] == '\0')  strcpy(rec.prov, "nd");
	if(rec.datan[0] == '\0')  strcpy(rec.datan, "n.d.");
	if(i == cur)
	 {
	  textcolor(COLBKINP);
	  textbackground(COLTEXTINP);
	  cprintf("%-26s %-22s %-4s %-8s \r\n", rec.indr, rec.citta, rec.prov, rec.datan);
	  textcolor(COLTEXTINP);
	  textbackground(COLBKINP);
	 }
	else
	  cprintf("%-26s %-22s %-4s %-8s\r\n", rec.indr, rec.citta, rec.prov, rec.datan);
       }

      ch = getch();	/* scelta cliente */
      if(ch == 0)
       {
	ch = getch();
	switch(ch)
	 {
	    case UP   : cur--;
			if(cur < 0) cur++;
			break;
	    case DOWN : cur++;
			if(cur == cont) cur--;
			break;
	 }
       }
      if(ch == 13)
       {
	quit = 1;
	pos = found[cur];
       }
      if(ch == 27)
       {
	clearbuffer();
	fclose(fp);
	return;
       }
     }
    window(1, 1, 80, 25);
   }
  else
    pos = found[0];

  view_mask();
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);
  setbuffer();
  for(i=0; i<NI; i++)     /* visualizza record */
   {
    textbackground(COLBKINP);
    textcolor(COLTEXTINP);
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  messagge("Desideri cancellare il cliente dall'archivio (S/N) ?");
  do
   {
    ch = getch();
    if(ch == 's' || ch == 'S')   /* cancellazione record */
     {
      rec.code = -1;
      fseek(fp, pos*sizeof(rec), 0);
      fwrite(&rec, sizeof(rec), 1, fp);
     }
   }  while(ch != 's' && ch != 'S' && ch != 'n' && ch != 'N');
  clearbuffer();
  fclose(fp);
 }   /* end cancel */

/* Visualizza una lista dei nomi dei clienti dell'archivio in ordine alfabetico */
/* Per scorrere la lista vengono utilizzati i tasti UP, DOWN, PagUp, PagDown    */
void list()
 {
  FILE *fp;           /* puntatore a struttura file */
  long i, j;          /* indici */
  char ch;            /* carattere di input */
  long pos; 	      /* posizione del file puntato */
  long nrec; 	      /* numero dei record dell'archivio */
  long found[700];    /* vettore contente le posizioni di tutti i record */
  long swap;	      /* variabile di swap per l'ordinamento */
  char string[2][45]; /* stringhe contenti nomi e cognomi per l'ordinamento */
  struct RECORD rec1, rec2;   /* record letti per l'ordinamento */
  int quit = 0;	              /* flag per l'uscita dalla scelta del cliente */
  long filecur = 0, cur = 0;  /* cursori per lo scorrimento della lista */
  int y;              /* coordinata y per la stampa della lista */

  if((fp = fopen(FILENAME, "rb")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  view_win();
  messagge("Lettura della lista in corso...");

  pos = 0;
  nrec = 0;
  while(!feof(fp))  /* memorizzazioni dei nomi nel vettore */
   {
    fseek(fp, pos*sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    if(!feof(fp))
     {
      if(rec.code >= 0)
       {
	found[nrec] = pos;
	nrec ++;
       }
      pos++;
     }
   }

  for(i=0; i<nrec; i++)			/* ordinamento della lista */
   {
    for(j=i; j<nrec; j++)
     {
      fseek(fp, found[i]*sizeof(rec1), 0);
      fread(&rec1, sizeof(rec1), 1, fp);
      strcpy(string[0], rec1.cognome);
      strcat(string[0], rec1.nome);
      fseek(fp, found[j]*sizeof(rec2), 0);
      fread(&rec2, sizeof(rec2), 1, fp);
      strcpy(string[1], rec2.cognome);
      strcat(string[1], rec2.nome);
      if(strcmp(string[0], string[1]) > 0)
       {
	swap = found[i];
	found[i] = found[j];
	found[j] = swap;
       }
     }
   }

  textcolor(COLTEXT);
  textbackground(COLBK);
  gotoxy(3, 23);
  cprintf("%c, %c, PagUp, PagDown:Scroll - INVIO:Visualizza cliente - ESC:Men— precedente", 24, 25);
  gotoxy(38, 5);
  cprintf("LISTA");
  gotoxy(58, 4);
  cprintf("Numero clienti:%d", nrec);
  gotoxy(3, 7);
  cprintf("  Cognome                Nome                   Nato il    Telefono");
  window(3, 8, 78, 21);
  textcolor(COLTEXTINP);
  textbackground(COLBKINP);
  clrscr();
  while(!quit)
   {
    y = 1;
    for(i=filecur; i<filecur+14 && i<nrec; i++)
     {
      fseek(fp, found[i]*sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      if(rec.datan[0] == '\0')  strcpy(rec.datan, "n.d.");
      if(rec.tel[0] == '\0')  strcpy(rec.tel, "n.d.");
      gotoxy(1, y);
      y++;
      if(i == cur)
       {
	textcolor(COLBKINP);
	textbackground(COLTEXTINP);
	cprintf("  %-22s %-22s %-10s %-15s ", rec.cognome, rec.nome, rec.datan, rec.tel);
	textcolor(COLTEXTINP);
	textbackground(COLBKINP);
       }
      else
	cprintf("  %-22s %-22s %-10s %-15s ", rec.cognome, rec.nome, rec.datan, rec.tel);
     }

    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      switch(ch)
       {
	    case UP   : cur--;
			if(cur < 0)  cur++;
			if(cur < filecur)  filecur--;
			break;
	    case DOWN : cur++;
			if(cur == nrec)  cur--;
			if(cur == filecur+14)  filecur++;
			break;
	    case PAGUP: cur -= 14;
			if(cur < 0)  cur = 0;
			filecur -= 14;
			if(filecur < 0)  filecur = 0;
			break;
	    case PAGDN: cur += 14;
			if(cur >= nrec)  cur = nrec - 1;
			if(nrec > 14)
			 {
			  filecur += 14;
			  if(filecur >= nrec-14)
			    filecur = nrec - 14;
			 }
			break;
       }
     }

    if(ch == 13)
     {
      view_mask();
      pos = found[cur];
      fseek(fp, found[i]*sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      messagge("Premi un tasto per tornare alla lista");
      fseek(fp, pos*sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      setbuffer();
      for(i=0; i<NI; i++)     /* visualizza record */
       {
	textbackground(COLBKINP);
	textcolor(COLTEXTINP);
	gotoxy(info[i].x+strlen(info[i].string), info[i].y);
	cprintf("%s", buffer[i]);
       }
      getch();
      textcolor(COLTEXT);
      textbackground(COLBK);
      gotoxy(3, 23);
      cprintf("%c, %c, PagUp, PagDown:Scroll - INVIO:Visualizza cliente - ESC:Men— precedente", 24, 25);
      gotoxy(38, 5);
      cprintf("LISTA");
      gotoxy(3, 7);
      cprintf("  Cognome                Nome                   Nato il    Telefono");
      window(3, 8, 78, 21);
      textcolor(COLTEXTINP);
      textbackground(COLBKINP);
      clrscr();
     }

    if(ch == 27)
     {
      clearbuffer();
      fclose(fp);
      return;
     }
   }
  window(1, 1, 80, 25);


  fclose(fp);
 }   /* end list */

/* Restituisce la prima posizione libera dell'archivio */
long getpos(FILE *fp)
 {
  long i = 0;

  do {
      fseek(fp, sizeof(rec)*i, 0);
      fread(&rec, sizeof(rec), 1, fp);
      i++;
     }  while(rec.code != -1 && !feof(fp));

  return(i-1);
 }     /* end getpos */

/* Visualizza la stringa mes in fondo allo schermo */
void messagge(char *mes)
 {
  textbackground(COLBK);
  textcolor(COLTEXT);

  window(3, 23, 78, 23);   /* pulisce scritta precedente */
  clrscr();

  window(1, 1, 80, 25);
  gotoxy(3, 23);
  cprintf("%s", mes);
 }    /* end messagge */

/* Legge una stringa (*string) nella posizione curx, cury dalle dimensioni  */
/* di max. La funzione restituisce 0 se viene premuto ESC, restituisce 1    */
/* quando viene accettata una stringa (viene premuto il tasto INVIO), 	    */
/* restituisce 2 se viene premuto il tasto UP.				    */
/* NOTE:                                                                    */
/* Prima di iniziare a battere la stringa, viene visualizzata sullo schermo */
/* la stringa *string prima che viene modificata.                           */
/* Se viene inizialmente premuto INVIO la stringa non viene modificata.     */
/* Se viene premuto UP la stringa precedente viene ripristinata.            */
int getstring(int curx, int cury, char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int i;	    /* indice */
  int quit = 0;     /* flag */
  char oldstr[65];  /* memorizza stringa nel caso in cui bisogna ripristinarla */

  strcpy(oldstr, string);   /* memorizza stringa in caso di ripristino */
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  gotoxy(curx, cury);
  for(i=0; i<max; i++) cprintf("_");
  gotoxy(curx, cury);
  textbackground(COLTEXTINP);
  textcolor(COLBKINP);
  cprintf("%s", string);
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);

  nc = 0; 	      /* azzeramento nc */
  while(!quit)
   {
    gotoxy(curx+nc, cury);
    ch = getch();
    if(nc == max)        /* se il cursore supera max stampa un blank */
     {                   /* altrimenti stampa il carattere           */
      textbackground(COLBK);
      textcolor(COLTEXT);
      cprintf(" ");
      textbackground(COLBKINP);
      textcolor(COLTEXTINP);
     }
    else
     {
      if(ch > 31)          /* se Š battuto un carattere lo memorizza nella  */
       {                   /* stringa e incrementa la posizione del cursore */
	if((97 <= ch) && (ch <=122))  ch -= 32;
	cprintf("%c", ch);
	string[nc] = ch;
	nc ++;
	if(nc > max)
	  nc --;
	for(i=nc; i<max; i++) cprintf("_");
       }
     }

    if(ch == 8)  /* se viene premuto BACK-SPACE la posizione del cursore Š  */
     {           /* decrementata e viene cancellato il carattere precedente */
      nc --;
      if(nc < 0)
	nc ++;
      gotoxy(curx+nc, cury);
      if(nc != max-1)
	printf("__");
      else
       {
	textbackground(COLBKINP);
	textcolor(COLTEXTINP);
	printf("_");
	textbackground(COLBK);
	textcolor(COLTEXT);
	cprintf(" ");
	textbackground(COLBKINP);
	textcolor(COLTEXTINP);
       }
     }

    if(ch == 13 || ch == 27)   quit = 1;  /* se viene premuto INVIO o ESC */

    if(ch == 0)
     {
      ch = getch();   /* doppia lettura per i tasti speciali */
      if(ch == 75)                /* tasto LEFT (uguale a BACKSPACE) */
       {
	nc --;
	if(nc < 0)
	  nc ++;
	gotoxy(curx+nc, cury);
	if(nc != max-1)
	  printf("__");
	else
	 {
	  textbackground(COLBKINP);
	  textcolor(COLTEXTINP);
	  printf("_");
	  textbackground(COLBK);
	  textcolor(COLTEXT);
	  cprintf(" ");
	  textbackground(COLBKINP);
	  textcolor(COLTEXTINP);
	 }
       }
      if(ch == 72)   quit = 1;      /* tasto UP */
     }
   }

  if((ch == 13 || 72) && nc != 0)
   {
    if(string[nc-1] == ' ') nc--; /* controlla se c'Š uno spazio per ultimo */
    printf("\n");      /* viene aggiunto uno \0 per indicare */
    string[nc] = '\0'; /* la fine della stringa              */
   }

  if(ch == 27)       /* se viene premuto ESC restituisce 0 */
   {
    strcpy(string, oldstr);   /* ripristino stringa precedente */
    clearbuffer();
    return 0;
   }

  gotoxy(curx, cury);
  cprintf("%s", string);

  if(ch == 72)       /* se viene premuto UP restituisce 2 */
   {
    strcpy(string, oldstr);   /* ripristino stringa precedente */
    gotoxy(curx, cury);
    for(i=0; i<max; i++) cprintf("_");
    gotoxy(curx, cury);
    cprintf("%s", string);    /* stampa stringa precedente */
    return 2;
   }

  return 1;          /* restituisce 1 */
 } /* end getstring */

/* Visualizza finestra principale del programma */
void view_win()
 {
  int i;       /* indice */

  textbackground(COLBK);
  window(1, 1, 80, 24);
  clrscr();
  window(1, 1, 80, 25);
  textcolor(COLTEXT);
  cprintf("É");
  for(i=0; i<78; i++) cprintf("Í");
  cprintf("»");
  for(i=2; i<=23; i++)
   {
    gotoxy(1, i);
    cprintf("º");
    gotoxy(80, i);
    cprintf("º");
   }
  gotoxy(80, 24);
  cprintf("¼");
  gotoxy(2, 24);
  for(i=0; i<78; i++) cprintf("Í");
  gotoxy(1, 24);
  cprintf("È");
  gotoxy(1, 3);
  cprintf("Ç");
  for(i=0; i<78; i++) cprintf("Ä");
  cprintf("¶");
  gotoxy(1, 22);
  cprintf("Ç");
  for(i=0; i<78; i++) cprintf("Ä");
  cprintf("¶");
  gotoxy(18, 2); cprintf("GESTIONE STUDIO LEGALE - Sirio  Ver 0.99 - 1996");
 }

/* Visualizza il men— del programma */
void view_menu()
 {
  int i;       /* indice */

  view_win();

  window(20, 6, 60, 18);
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  clrscr();
  window(1, 1, 80, 25);
  gotoxy(20, 6);
  cprintf("É");
  for(i=0; i<39; i++) cprintf("Í");
  cprintf("»");
  for(i=0; i<=11; i++)
   {
    gotoxy(60, 7+i);
    cprintf("º");
   }
  gotoxy(60, 18);
  cprintf("¼");
  gotoxy(21, 18);
  for(i=0; i<39; i++) cprintf("Í");
  gotoxy(20, 18);
  cprintf("È");
  for(i=0; i<11; i++)
   {
    gotoxy(20, 7+i);
    cprintf("º");
   }
  window(22, 7, 59, 17);
  cprintf("           MENU' PRINCIPALE\r\n\n");
  cprintf("1. Inserimento di un nuovo cliente\r\n");
  cprintf("2. Visualizzazione scheda del cliente\r\n");
  cprintf("3. Men— delle cause\r\n");
  cprintf("4. Modifica scheda del cliente\r\n");
  cprintf("5. Cancellazione scheda\r\n");
  cprintf("6. Lista clienti\r\n");
  cprintf("7. Stampa scheda del cliente\r\n");
  cprintf("8. Uscita dal programma");
  window(1, 1, 80, 25);
 }   /* end view_menu */

void view_menu_case()
 {
  int i;       /* indice */

  view_win();

  window(20, 6, 60, 18);
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  clrscr();
  window(1, 1, 80, 25);
  gotoxy(20, 6);
  cprintf("É");
  for(i=0; i<39; i++) cprintf("Í");
  cprintf("»");
  for(i=0; i<=11; i++)
   {
    gotoxy(60, 7+i);
    cprintf("º");
   }
  gotoxy(60, 18);
  cprintf("¼");
  gotoxy(21, 18);
  for(i=0; i<39; i++) cprintf("Í");
  gotoxy(20, 18);
  cprintf("È");
  for(i=0; i<11; i++)
   {
    gotoxy(20, 7+i);
    cprintf("º");
   }
  window(22, 7, 59, 17);
  cprintf("             MENU' CAUSE\r\n\n");
  cprintf("1. Inserimento di una nuova causa\r\n");
  cprintf("2. Aggiornamento causa in corso\r\n");
  cprintf("3. Elenco cause in corso\r\n");
  cprintf("4. Elenco cause del cliente\r\n");
  cprintf("5. Elenco cause vinte e perse\r\n");
  cprintf("6. Men— precedente\r\n");
  window(1, 1, 80, 25);
 }   /* end view_menu_case */

/* Visualizza la maschera del programma */
void view_mask()
 {
  int i;       /* indice */

  view_win();

  for(i=0; i<NI; i++)    /* visualizza campi del record */
   {
    textbackground(COLBK);
    textcolor(COLTEXT);
    gotoxy(info[i].x, info[i].y);
    cprintf("%s", info[i].string);
    textbackground(COLBKINP);
    window(info[i].x+strlen(info[i].string), info[i].y,
	   info[i].x+strlen(info[i].string)+info[i].len-1, info[i].y);
    clrscr();
    window(1, 1, 80, 25);
   }
 }   /* end mask */

/* Stampa la scheda di un cliente */
void print()
 {
  FILE *fp;       /* puntatore a struttura file */
  long pos;       /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */
  char string[2][21]; /* nome e cognome */
  long found[15]; /* vettore contente le posizioni dei record trovati */
  int cont;       /* conta il numero dei record trovati */
  int quit = 0;   /* flag per l'uscita dalla scelta dei nomi */
  int cur = 0;	  /* cursore della scelta dei nomi */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste */
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  string[0][0] = '\0';   /* per la funzione getstring */
  string[1][0] = '\0';

  view_win();
  for(i=0; i<2; i++)    /* visualizza campi del record */
   {
    textbackground(COLBK);
    textcolor(COLTEXT);
    gotoxy(info[i].x, info[i].y);
    cprintf("%s", info[i].string);
    textbackground(COLBKINP);
    window(info[i].x+strlen(info[i].string), info[i].y,
	   info[i].x+strlen(info[i].string)+info[i].len-1, info[i].y);
    clrscr();
    window(1, 1, 80, 25);
   }

  messagge("Inserisci il cognome e il nome del cliente da cancellare");
  for(i=0; i<2; i++)      /* inserimento nome e cognome */
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     string[i], info[i].len);
    if(ctrl == 2 && i != 0) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = 3;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }

  pos = 0;
  cont = 0;
  while(!feof(fp))  /* ricerca del nome e memorizzazione nel vettore */
   {
    fseek(fp, pos*sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    if(!feof(fp))
     {
      if((strcmp(string[0], rec.cognome) == 0) && (strcmp(string[1], rec.nome) == 0) && (rec.code >= 0))
       {
	found[cont] = pos;
	cont ++;
       }
      pos++;
     }
   }

  if(!cont)
   {
    messagge("Il cliente richiesto non Š presente in archivio");
    getch();
    fclose(fp);
    return;
   }

  if(cont > 1)
   {
    view_win();
    messagge("Sono state trovate pi— schede. Scegliere una con i tasti cursore");
    textcolor(COLTEXT);
    textbackground(COLBK);
    gotoxy(3, 5);
    cprintf("%s %s", string[0], string[1]);
    gotoxy(3, 7);
    cprintf("Indirizzo                  Citt…                  Pr.  Data Nascita");
    window(3, 8, 78, 21);
    while(!quit)
     {
      textcolor(COLTEXTINP);
      textbackground(COLBKINP);
      clrscr();
      for(i=0; i<cont; i++)
       {
	fseek(fp, found[i]*sizeof(rec), 0);
	fread(&rec, sizeof(rec), 1, fp);
	if(rec.indr[0] == '\0')  strcpy(rec.indr, "n.d.");
	if(rec.citta[0] == '\0')  strcpy(rec.citta, "n.d.");
	if(rec.prov[0] == '\0')  strcpy(rec.prov, "nd");
	if(rec.datan[0] == '\0')  strcpy(rec.datan, "n.d.");
	if(i == cur)
	 {
	  textcolor(COLBKINP);
	  textbackground(COLTEXTINP);
	  cprintf("%-26s %-22s %-4s %-8s \r\n", rec.indr, rec.citta, rec.prov, rec.datan);
	  textcolor(COLTEXTINP);
	  textbackground(COLBKINP);
	 }
	else
	  cprintf("%-26s %-22s %-4s %-8s\r\n", rec.indr, rec.citta, rec.prov, rec.datan);
       }

      ch = getch();	/* scelta cliente */
      if(ch == 0)
       {
	ch = getch();
	switch(ch)
	 {
	    case UP   : cur--;
			if(cur < 0) cur++;
			break;
	    case DOWN : cur++;
			if(cur == cont) cur--;
			break;
	 }
       }
      if(ch == 13)
       {
	quit = 1;
	pos = found[cur];
       }
      if(ch == 27)
       {
	clearbuffer();
	fclose(fp);
	return;
       }
     }
    window(1, 1, 80, 25);
   }
  else
    pos = found[0];

  view_mask();
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);
  setbuffer();
  for(i=0; i<NI; i++)     /* visualizza record */
   {
    textbackground(COLBKINP);
    textcolor(COLTEXTINP);
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  messagge("Desideri stampare la scheda del cliente (S/N) ?");
  do
   {
    ch = getch();
    if(ch == 's' || ch == 'S')   /* cancellazione record */
     {
      messagge("Preparare la stampante e premere un tasto per iniziare la stampa");
      getch();
      textbackground(BLACK);
      textcolor(LIGHTGRAY);
      clrscr();		   /* stampa */
      fprintf(stdprn, "É");
      for(i=0; i<78; i++)  fprintf(stdprn, "Í");
      fprintf(stdprn, "»\n");
      fprintf(stdprn, "º                 GESTIONE STUDIO LEGALE - Sirio   Ver 1.0 - 1996              º\n");
      fprintf(stdprn, "Ç");
      for(i=0; i<78; i++) fprintf(stdprn, "Ä");
      fprintf(stdprn, "¶");
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "º  CODICE:%-3d                                                                  º\n", rec.code);
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "º  COGNOME:%-20s  NOME:%-20s                     º\n", rec.cognome, rec.nome);
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "º  INDIRIZZO:%-25s  CITTA:%-21s  PR:%-2s   º\n", rec.indr, rec.citta, rec.prov);
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "º  ANNOTAZIONI:%-59s     º\n", rec.note1);
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "º              %-59s     º\n", rec.note2);
      fprintf(stdprn, "º                                                                              º\n");
      fprintf(stdprn, "È");
      for(i=0; i<78; i++)  fprintf(stdprn, "Í");
      fprintf(stdprn, "¼\n");
     }
   }  while(ch != 's' && ch != 'S' && ch != 'n' && ch != 'N');
  clearbuffer();
  fclose(fp);
 }  /* end of print */