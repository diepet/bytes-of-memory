/*
   SIRIO Ver 1.0 - GESTIONE STUDIO MEDICO
   Realizzato dalla 5ø G inf 1996
*/

#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>

#define NI 15            /* numero indici */

#define FILENAME "ARCHIVIO.DAT"        /* nome del file archivio */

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
void mask();             /* visualizza maschera */
void messagge(char *);   /* visualizza messaggio in fondo alla schermo */
void insert();           /* inserisce record */
void modify();           /* modifica record */
void cancel();           /* cancella record */
void scheda();           /* gestione schede paziente */
void list();		 /* lista pazienti */
void print();		 /* stampa scheda del paziente */
void setbuffer();        /* copia il record nel buffer */
void setrecord();        /* copia il buffer nel record */
void clearbuffer();	 /* pulisce il buffer */
int getpos(FILE *);      /* restituisce la prima posizione del file */
int getstring(int, int, char *, int);  /* legge una stringa limitata */

struct RECORD {     /* struttura del record */
	       int code;  /* codice del paziente */
	       char cognome[21];  /* dati anagrafici */
	       char nome[21];
	       char indr[26];
	       char citta[22];
	       char prov[3];
	       char datan[9];
	       char tel[16];
	       char sex[2];
	       char gruppo[5];
	       char codfisc[17];
	       char tessera[15];
	       char datam[9];
	       char note1[60];
	       char note2[60];
	       int link;  /* numero delle schede del paziente */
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
  textbackground(0);
  clrscr();
  init_info();
  while(1)
   {
    mask();
    messagge("Inserimento - Scheda - Modifica - Cancella - Lista - Print - Fine");
    switch(getch() | 32)
       {
	  case 'i' : insert();
		     break;
	  case 's' : scheda();
		     break;
	  case 'm' : modify();
		     break;
	  case 'c' : cancel();
		     break;
	  case 'l' : list();
		     break;
	  case 'p' : print();
		     break;
	  case 'f' : textbackground(0);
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
  strcpy(info[0].string, "CODICE:");          info[0].len = 3;   info[0].x = 4;   info[0].y = 5;
  strcpy(info[1].string, "COGNOME:");         info[1].len = 20;  info[1].x = 4;   info[1].y = 7;
  strcpy(info[2].string, "NOME:");            info[2].len = 20;  info[2].x = 35;  info[2].y = 7;
  strcpy(info[3].string, "INDIRIZZO:");       info[3].len = 25;  info[3].x = 4;   info[3].y = 9;
  strcpy(info[4].string, "CITTA:");           info[4].len = 21;  info[4].x = 42;  info[4].y = 9;
  strcpy(info[5].string, "PR:");              info[5].len = 2;   info[5].x = 71;  info[5].y = 9;
  strcpy(info[6].string, "DATA NASCITA:");    info[6].len = 8;   info[6].x = 4;   info[6].y = 11;
  strcpy(info[7].string, "TELEFONO:");        info[7].len = 15;  info[7].x = 27;  info[7].y = 11;
  strcpy(info[8].string, "SESSO:");           info[8].len = 1;   info[8].x = 53;  info[8].y = 11;
  strcpy(info[9].string, "GRUPPO:");          info[9].len = 4;   info[9].x = 62;  info[9].y = 11;
  strcpy(info[10].string, "CODICE FISCALE:"); info[10].len = 16; info[10].x = 4;  info[10].y = 13;
  strcpy(info[11].string, "TESSERA:");        info[11].len = 14; info[11].x = 37; info[11].y = 13;
  strcpy(info[12].string, "DATA DECESSO:");   info[12].len = 8;  info[12].x = 4;  info[12].y = 15;
  strcpy(info[13].string, "ANNOTAZIONI:");    info[13].len = 59; info[13].x = 4;  info[13].y = 17;
  strcpy(info[14].string, "            ");    info[14].len = 59; info[14].x = 4;  info[14].y = 19;
 }   /* end init_info */

/* Copia in memoria il record letto dal disco */
void setbuffer()
 {
  strcpy(buffer[1], rec.cognome);
  strcpy(buffer[2], rec.nome);
  strcpy(buffer[3], rec.indr);
  strcpy(buffer[4], rec.citta);
  strcpy(buffer[5], rec.prov);
  strcpy(buffer[6], rec.datan);
  strcpy(buffer[7], rec.tel);
  strcpy(buffer[8], rec.sex);
  strcpy(buffer[9], rec.gruppo);
  strcpy(buffer[10], rec.codfisc);
  strcpy(buffer[11], rec.tessera);
  strcpy(buffer[12], rec.datam);
  strcpy(buffer[13], rec.note1);
  strcpy(buffer[14], rec.note2);
 }   /* end setbuffer */

/* Copia nella struttura rec il contenuto del buffer */
void setrecord()
 {
  strcpy(rec.cognome, buffer[1]);
  strcpy(rec.nome, buffer[2]);
  strcpy(rec.indr, buffer[3]);
  strcpy(rec.citta, buffer[4]);
  strcpy(rec.prov, buffer[5]);
  strcpy(rec.datan, buffer[6]);
  strcpy(rec.tel, buffer[7]);
  strcpy(rec.sex, buffer[8]);
  strcpy(rec.gruppo, buffer[9]);
  strcpy(rec.codfisc, buffer[10]);
  strcpy(rec.tessera, buffer[11]);
  strcpy(rec.datam, buffer[12]);
  strcpy(rec.note1, buffer[13]);
  strcpy(rec.note2, buffer[14]);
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
  int pos;     /* posizione del record */
  int i;       /* indice */
  int ctrl;    /* controllo input */

  if((fp = fopen(FILENAME, "rb+")) == NULL) /* se il file non esiste lo crea */
   {
    fp = fopen(FILENAME, "wb+");
    rec.code = -1;
    fwrite(&rec, sizeof(rec), 1, fp);
   }

  pos = getpos(fp);
  rec.code = pos + 1;
  messagge("Inserisci i dati del nuovo paziente (ESC per terminare)");
  gotoxy(info[0].x+strlen(info[0].string), info[0].y);
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  cprintf("%d", rec.code);
  for(i=1; i<NI; i++)
   {
    ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		     buffer[i], info[i].len);
    if(ctrl == 2 && i != 1) i -= 2;  /* se viene premuto UP */
    if(ctrl == 0) i = NI;	     /* se viene premuto ESC */
   }

  if(ctrl == 0)    /* eventuale uscita */
   {
    fclose(fp);
    return;
   }

  setrecord();
  rec.link = 0;
  fseek(fp, pos*sizeof(rec), 0);
  fwrite(&rec, sizeof(rec), 1, fp);  /* scrittura definita del record */
  clearbuffer();
  fclose(fp);
 }   /* end insert */

/* Modifica un record dell'archivio. Se viene scelto un record cancellato */
/* il programma chide se ripristinarlo 					  */
void modify()
 {
  FILE *fp;       /* puntatore a struttura file */
  int pos;        /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */

  if((fp = fopen(FILENAME, "rb+")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  messagge("Inserisci il codice del paziente che vuoi modificare");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  if(!getstring(info[0].x+strlen(info[0].string), info[0].y, buffer[0], info[0].len))
   {          /* eventuale uscita */
    fclose(fp);
    return;
   }
  pos = atoi(buffer[0]) - 1;
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);

  if(rec.code != (pos+1) && rec.code != -1) /* per controllare se il record */
   {                                        /* inserito Š maggiore del      */
    messagge("Il record non esiste");	    /* numero dei record del file   */
    getch();
    clearbuffer();
    return;
   }

  setbuffer();
  for(i=1; i<NI; i++)     /* visualizza record */
   {
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  if(rec.code == -1)
   {
    messagge("Il record scelto Š stato cancellato, vuoi ripristinarlo (S/N) ?");
    ch = getch();
    if(ch == 's' || ch == 'S')   /* ripristino record */
     {
      rec.code = pos + 1;
      fseek(fp, pos*sizeof(rec), 0);
      fwrite(&rec, sizeof(rec), 1, fp);
     }
   }
  else
   {
    for(i=1; i<NI; i++)           /* modifica record */
     {
      ctrl = getstring(info[i].x+strlen(info[i].string), info[i].y,
		       buffer[i], info[i].len);
      if(ctrl == 2 && i != 1) i -= 2;
      if(ctrl == 0) i = NI;
     }
    if(ctrl == 1)     /* scrittura del record modificato */
     {
      setrecord();
      fseek(fp, pos*sizeof(rec), 0);
      fwrite(&rec, sizeof(rec), 1, fp);
     }
   }
  clearbuffer();
  fclose(fp);
 }  /* end modify */

/* Cancella un record dall'archivio ponendo il codice del paziente a -1 */
void cancel()
 {
  FILE *fp;    /* puntatore a struttura file */
  int pos;     /* posizione record */
  int i;       /* indice */
  char ch;     /* carattere per la conferma */

  if((fp = fopen(FILENAME, "rb+")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  messagge("Inserisci il codice del paziente che vuoi cancellare");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  if(!getstring(info[0].x+strlen(info[0].string), info[0].y, buffer[0], info[0].len))
   {   /* eventuale uscita */
    fclose(fp);
    return;
   }
  pos = atoi(buffer[0]) - 1;
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);

  if(rec.code != (pos + 1) || rec.code == -1) /* controlla eventuale errore */
   {
    messagge("Il record non esiste o Š stato cancellato");
    getch();
    clearbuffer();
    return;
   }

  setbuffer();
  for(i=1; i<NI; i++)    /* visualizza record */
   {
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  messagge("Vuoi cancellare il record (S/N) ?");
  ch = getch();
  if(ch == 's' || ch == 'S')   /* cancellazione record */
   {
    rec.code = -1;
    fseek(fp, pos*sizeof(rec), 0);
    fwrite(&rec, sizeof(rec), 1, fp);
   }
  clearbuffer();
  fclose(fp);
 }   /* end cancel */

/* Visualizza un men— che permette di aggiungere una scheda o modificarne  */
/* una gi… esistente. Le schede dei pazienti vengono compilate utilizzando */
/* l'editor di testi fornito con il sistema operativo DOS		   */
void scheda()
 {
  FILE *fp;         /* puntatore a struttura file */
  int pos;          /* posizione record */
  int i;	    /* indice */
  int quit = 0;     /* flag per il Menu Scheda */
  int scheda;	    /* numero della scheda da modificare */
  char ch;          /* carattere per la conferma */
  char command[20]; /* stringa contente il comando DOS da eseguire */

  if((fp = fopen(FILENAME, "rb+")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  command[0] = '\0';

  messagge("Inserisci il codice del paziente");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  if(!getstring(info[0].x+strlen(info[0].string), info[0].y, buffer[0], info[0].len))
   {          /* eventuale uscita */
    fclose(fp);
    return;
   }
  pos = atoi(buffer[0]) - 1;
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);

  if(rec.code != (pos + 1) || rec.code == -1) /* controlla eventuale errore */
   {
    messagge("Il record non esiste");
    getch();
    clearbuffer();
    return;
   }

  setbuffer();
  for(i=1; i<NI; i++)    /* visualizza record e numero schede */
   {
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }
  textbackground(COLBK);
  textcolor(COLTEXT);
  gotoxy(40, 5);
  cprintf("Numero Schede:");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  window(54, 5, 57, 5);
  clrscr();
  cprintf("%d", rec.link);
  window(1, 1, 80, 25);

  while(!quit)
   {
     messagge("Men— Scheda: Aggiungi - Modifica - Precedente");
     switch(getch() | 32)
       {
	 case 'a' : rec.link++;                    /* aggiunge una scheda */
		    fseek(fp, pos*sizeof(rec), 0);
		    fwrite(&rec, sizeof(rec), 1, fp);
		    sprintf(command, "edit %08d.%03d", rec.code, rec.link);
		    system(command);
		    quit = 1;
		    break;
	 case 'm' : messagge("Inserisci il numero della scheda:"); /* modifca una scheda */
		    getstring(36, 23, command, 3); /* command viene utilizzato come buffer */
		    scheda = atoi(command);
		    if(scheda > rec.link)
		     {
		      messagge("La scheda non esiste");
		      getch();
		     }
		    else
		     {
		      sprintf(command, "edit %08d.%03d", rec.code, scheda);
		      system(command);
		     }
		    quit = 1;
		    break;
	 case 'p' : quit = 1;      /* menu precedente */
		    break;
       }
    }
  clearbuffer();
  fclose(fp);
 }   /* end scheda */

/* Visualizza una lista dei nomi dei pazienti dell'archivio con il propio   */
/* codice. La lista visualizza anche i record cancellati evidenziandoli con */
/* un altro colore. Per scorrere la lista vengono utilizzati i tasti UP,    */
/* DOWN, PagUp, PagDown							    */
void list()
 {
  FILE *fp;         /* puntatore a struttura file */
  int curfile = 0;  /* posizione cursore del file */
  int i;            /* indice */
  char ch;          /* carattere di input */

  if((fp = fopen(FILENAME, "rb")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  textbackground(COLBK);
  textcolor(COLTEXT);
  gotoxy(3, 4);
  cprintf("CODICE    COGNOME                NOME");
  messagge("Usa i tasti UP-DOWN e PagUp-PagDn per scorrere la lista (ESC per smettere)");
  window(3, 5, 79, 21);
  while(ch != 27)
   {
    clrscr();
    for(i=curfile; i<curfile+16; i++)  /* visualizza 16 record */
     {
      fseek(fp, i*sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      if(feof(fp))   i = curfile + 16;
      if(rec.code != -1 && !feof(fp))  /* visualizza record */
	cprintf("%-9d %-22s %-s\r\n", rec.code, rec.cognome, rec.nome);
      else
       if(rec.code == -1 && !feof(fp))
	{
	 textcolor(COLRECCAN); /* visualizza record cancellati diversamente */
	 cprintf("%-9d %-22s %-s\r\n", i+1, rec.cognome, rec.nome);
	 textcolor(COLTEXT);
	}
     }

    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      switch(ch)        /* tasti per scorrere la lista */
	{
	   case UP : if(curfile != 0)  curfile --;
		     break;
	  case DOWN: if(!feof(fp))  curfile ++;
		     break;
	 case PAGUP: if(curfile < 16)
		       curfile = 0;
		     else
		       curfile -= 15;
		     break;
	 case PAGDN: if(!feof(fp))  curfile += 15;
		     break;
	}
     }
   }
  fclose(fp);
 }   /* end list */

/* Restituisce la prima posizione libera dell'archivio */
int getpos(FILE *fp)
 {
  int i = 0;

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

/* Visualizza la maschera del programma */
void mask()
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
  gotoxy(4, 2); cprintf("GESTIONE STUDIO MEDICO - Sirio  Ver 1.0 Copyright(c) 1996 by 5ø G inf.");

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

/* Stampa la scheda di un paziente */
void print()
 {
  FILE *fp;       /* puntatore a struttura file */
  int pos;        /* posizione del record */
  int i;	  /* indice */
  int ctrl;	  /* controllo input */
  char ch;	  /* carattere per la conferma */

  if((fp = fopen(FILENAME, "rb+")) == NULL)
   {
    messagge("Errore apertura file");
    getch();
    return;
   }

  messagge("Inserisci il codice del paziente che vuoi modificare");
  textbackground(COLBKINP);
  textcolor(COLTEXTINP);
  if(!getstring(info[0].x+strlen(info[0].string), info[0].y, buffer[0], info[0].len))
   {          /* eventuale uscita */
    fclose(fp);
    return;
   }
  pos = atoi(buffer[0]) - 1;
  fseek(fp, pos*sizeof(rec), 0);
  fread(&rec, sizeof(rec), 1, fp);

  if(rec.code != (pos + 1) || rec.code == -1) /* controlla eventuale errore */
   {
    messagge("Il record non esiste");
    getch();
    clearbuffer();
    return;
   }

  setbuffer();
  for(i=1; i<NI; i++)     /* visualizza record */
   {
    gotoxy(info[i].x+strlen(info[i].string), info[i].y);
    cprintf("%s", buffer[i]);
   }

  messagge("Vuoi stampare il record (S/N) ?");  /* scelta conferma */
  ch = getch();
  if(ch == 's' || ch == 'S')
   {
    textbackground(BLACK);
    textcolor(LIGHTGRAY);
    clrscr();		   /* stampa */
    fprintf(stdprn, "É");
    for(i=0; i<78; i++)  fprintf(stdprn, "Í");
    fprintf(stdprn, "»\n");
    fprintf(stdprn, "º    GESTIONE STUDIO MEDICO - Sirio  Ver 1.0 Copyright(c) 1996 by 5ø G inf.    º\n");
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
    fprintf(stdprn, "º  DATA NASCITA:%-8s  TELEFONO:%-15s  SESSO:%-1s  GRUPPO:%-4s      º\n", rec.datan, rec.tel, rec.sex, rec.gruppo);
    fprintf(stdprn, "º                                                                              º\n");
    fprintf(stdprn, "º  CODICE FISCALE:%-16s   TESSERA:%-14s                          º\n", rec.codfisc, rec.tessera);
    fprintf(stdprn, "º                                                                              º\n");
    fprintf(stdprn, "º  ANNOTAZIONI:%-59s     º\n", rec.note1);
    fprintf(stdprn, "º                                                                              º\n");
    fprintf(stdprn, "º              %-59s     º\n", rec.note2);
    fprintf(stdprn, "º                                                                              º\n");
    fprintf(stdprn, "È");
    for(i=0; i<78; i++)  fprintf(stdprn, "Í");
    fprintf(stdprn, "¼\n");
   }

  clearbuffer();
  fclose(fp);
 }