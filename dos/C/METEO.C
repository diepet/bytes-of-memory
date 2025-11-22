/*
   Dopo aver creato un file di prova contente i valori (casuali) della
   temperatura, della pressione, e dell'umidit… dell'anno 1995; un men—
   consente di visualizzare i valori di un giorno (ed il loro grafico) e
   i valori massimi e minimi di un intervallo di tempo (ed il loro grafico).
   Uscendo dal programma il file di prova creato inizialmente verr…
   cancellato.

					Realizzato da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <graphics.h>

#define MINTEMP -20
#define MAXTEMP 55
#define MINPRESS 750
#define MAXPRESS 1050
#define MINHUMID 0.01
#define MAXHUMID 1.00

void make_file(); /* crea un file di prova */

void set_pos_norm();   /* setta vettore delle posizioni se l'anno Š normale */
void set_pos_bisest(); /* setta vettore delle posizioni se l'anno Š bisestile */
void val_day();	       /* visualizza valori metereologici di un giorno */
void graph_val_day();  /* visualizza grafico dei valori metereologici di un giorno */
void min_max_val();    /* visualizza valori minimi e massimi di un intervallo */
void graph_min_max_val(); /* visualizza grafico dei minimi e massimi di un intervallo */
void mask();           /* visualizza maschera principale del programma */
int rec_pos(int, int); /* restituisce la posizione del record da una data */
void data_rec(int, int *, int *); /* dalla posizione del record calcola la data */

struct RECORD {		     	/* creazione struttura RECORD */
		int temp[24];
		int press[24];
		float humid[24];
	      };

struct RECORD rec;  /* dichiarazione struttura contente i valori meteorologici di un giorno */

int pos[13]; /* vettore che indica le posizioni iniziali sul file di ogni mese */

void main()
 {
  clrscr();
  printf("Creazione file...");
  make_file();
  while(1)
   {
    clrscr();
    mask();
    switch(getch())
     {
	case '1': clrscr();
		  val_day();
		  break;
	case '2': clrscr();
		  graph_val_day();
		  break;
	case '3': clrscr();
		  min_max_val();
		  break;
	case '4': graph_min_max_val();
		  break;
	case '5': remove("1995");
		  clrscr();
		  exit(0);
     }
   }
 }

void set_pos_norm()
 {
  pos[0] = 0;         /* gennaio   */
  pos[1] = 31;        /* febbraio  */
  pos[2] = 59;        /* marzo     */
  pos[3] = 90;        /* aprile    */
  pos[4] = 120;       /* maggio    */
  pos[5] = 151;       /* giugno    */
  pos[6] = 181;       /* luglio    */
  pos[7] = 212;       /* agosto    */
  pos[8] = 243;       /* settembre */
  pos[9] = 273;       /* ottobre   */
  pos[10] = 304;      /* novembre  */
  pos[11] = 334;      /* dicembre  */
  pos[12] = 365;      /* necessario per il controllo in rec_pos() */
 }

void set_pos_bisest()
 {
  pos[0] = 0;         /* gennaio   */
  pos[1] = 31;        /* febbraio  */
  pos[2] = 60;        /* marzo     */
  pos[3] = 91;        /* aprile    */
  pos[4] = 121;       /* maggio    */
  pos[5] = 152;       /* giugno    */
  pos[6] = 182;       /* luglio    */
  pos[7] = 213;       /* agosto    */
  pos[8] = 244;       /* settembre */
  pos[9] = 274;       /* ottobre   */
  pos[10] = 305;      /* novembre  */
  pos[11] = 335;      /* dicembre  */
  pos[12] = 366;      /* necessario per il controllo in rec_pos() */
 }

void val_day()
 {
  char buffer[10];    /* buffer */
  int day, month;     /* giorno e mese della data */
  char year[5];       /* anno della data */
  int numrec;         /* numero del record sul file */
  FILE *fp;	      /* puntatore alla struttura FILE */
  int i, j;

  printf("Inserisci il giorno:");
  day = atoi(gets(buffer));
  printf("Inserisci il mese:");
  month = atoi(gets(buffer));
  printf("Inserisci l'anno:");
  gets(year);

  if((fp = fopen(year, "rb")) == NULL)
    printf("\n\nErrore apertura file");
  else
   {
    if(atoi(year) % 4 == 0)
      set_pos_bisest();
    else
      set_pos_norm();
    numrec = rec_pos(day, month);
    if(numrec < 0)
     {
      printf("\n\nData errata");
      getch();
      return;
     }
    fseek(fp, (long) numrec * sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);
    for(i=0; i<24; i++)
      printf("%d:\t%d \t%d \t%0.2f\n", i, rec.temp[i], rec.press[i], rec.humid[i]);
   }
  getch();
  fclose(fp);
 }

void graph_val_day()
 {
  char buffer[80];    /* buffer */
  int day, month;     /* giorno e mese della data */
  char year[5];       /* anno della data */
  int numrec;         /* numero del record sul file */
  FILE *fp;	      /* puntatore alla struttura FILE */
  int i, j;           /* indici */
  int gdriver = DETECT, gmode, errorcode; /* variabilil per modalit… grafica */
  float unittemp, unitpress, unithumid; /* unit… di misure (in pixel) dei valori */
  float unitx;	      /* unit… di misura dell'asse x */
  int ord;  	      /* posizione y sullo schermo dell'ordinata */

  printf("Inserisci il giorno:");
  day = atoi(gets(buffer));
  printf("Inserisci il mese:");
  month = atoi(gets(buffer));
  printf("Inserisci l'anno:");
  gets(year);

  if((fp = fopen(year, "rb")) == NULL)
   {
    printf("\n\nErrore apertura file");
    getch();
   }
  else
   {
    if(atoi(year) % 4 == 0)
      set_pos_bisest();
    else
      set_pos_norm();
    numrec = rec_pos(day, month);
    if(numrec < 0)
     {
      printf("\n\nData errata");
      getch();
      return;
     }
    fseek(fp, (long) numrec * sizeof(rec), 0);
    fread(&rec, sizeof(rec), 1, fp);

    initgraph(&gdriver, &gmode, "graphic"); /* inizializza grafica */
    errorcode = graphresult();
    if (errorcode != grOk)
     {
       printf("\nGraphics error: %s\n", grapherrormsg(errorcode));
       printf("Press any key to halt:");
       getch();
       return;
     }

    unitx = (float) getmaxx() / 24;   /* inizializza variabili */
    unittemp = (float) getmaxy() / (MAXTEMP - MINTEMP);
    unitpress = (float) getmaxy() / (MAXPRESS - MINPRESS);
    unithumid = (float) getmaxy() / ((MAXHUMID*100) - (MINHUMID*100));

		       /* Grafico delle temperature */
    setcolor(15);
    settextjustify(RIGHT_TEXT, TOP_TEXT);
    sprintf(buffer, "Temperature del giorno %d/%d/%d", day, month, atoi(year));
    outtextxy(getmaxx(), 0, buffer);
    ord = unittemp * MAXTEMP;

    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    outtextxy(2, ord+2, "0 Cø");
    sprintf(buffer, "%d Cø", MAXTEMP);
    outtextxy(0, 0, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%d Cø", MINTEMP);
    outtextxy(0, getmaxy(), buffer);

    setcolor(9);
    for(i=0; i<23; i++)
      line(i*unitx, ord-(rec.temp[i]*unittemp), (i+1)*unitx, ord-(rec.temp[i+1]*unittemp));
    getch();
    cleardevice();
		       /* Grafico delle pressioni */
    setcolor(15);
    settextjustify(RIGHT_TEXT, TOP_TEXT);
    sprintf(buffer, "Pressioni del giorno %d/%d/%d", day, month, atoi(year));
    outtextxy(getmaxx(), 0, buffer);
    ord = getmaxy();

    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    sprintf(buffer, "%d mb", MAXPRESS);
    outtextxy(2, 2, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%d mb", MINPRESS);
    outtextxy(2, getmaxy()-2, buffer);

    setcolor(10);
    for(i=0; i<23; i++)
      line(i*unitx, ord-((rec.press[i]-MINPRESS)*unitpress), (i+1)*unitx, ord-((rec.press[i+1]-MINPRESS)*unitpress));
    getch();
    cleardevice();
			  /* Grafico delle umidit… */
    setcolor(15);
    settextjustify(RIGHT_TEXT, TOP_TEXT);
    sprintf(buffer, "Umidit… del giorno %d/%d/%d", day, month, atoi(year));
    outtextxy(getmaxx(), 0, buffer);
    ord = getmaxy();

    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    sprintf(buffer, "%0.2f ", MAXHUMID);
    outtextxy(2, 2, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%0.2f ", MINHUMID);
    outtextxy(2, getmaxy()-2, buffer);

    setcolor(11);
    for(i=0; i<23; i++)
      line(i*unitx, ord-(((rec.humid[i]*100)-(MINHUMID*100))*unithumid), (i+1)*unitx, ord-(((rec.humid[i+1]*100)-(MINHUMID*100))*unithumid));
    getch();
    cleardevice();
   }
  fclose(fp);
  closegraph();
 }

void min_max_val()
 {
  char buffer[80];
  int i, j;
  FILE *fp;
  int startrec, endrec;
  int startday, startmonth, endday, endmonth;
  char year[5];
  int day, month;
  int tempmin, tempmax, pressmin, pressmax;
  float humidmin, humidmax;
  int hourtempmin, hourtempmax;
  int hourpressmin, hourpressmax;
  int hourhumidmin, hourhumidmax;

  printf("Inserisci il giorno iniziale:");
  startday = atoi(gets(buffer));
  printf("Inserisci il mese iniziale:");
  startmonth = atoi(gets(buffer));
  printf("Inserisci il giorno finale:");
  endday = atoi(gets(buffer));
  printf("Inserisci il mese finale:");
  endmonth = atoi(gets(buffer));
  printf("Inserisci l'anno:");
  gets(year);

  if((fp = fopen(year, "rb")) == NULL)
   {
    printf("\n\nErrore apertura file");
    getch();
   }
  else
   {
    if(atoi(year) % 4 == 0)
      set_pos_bisest();
    else
      set_pos_norm();
    startrec = rec_pos(startday, startmonth);
    endrec = rec_pos(endday, endmonth);
    if(startrec < 0 || endrec < 0 || endrec < startrec)
     {
      printf("\n\nDate errate");
      getch();
      return;
     }
    clrscr();
    printf("GIORNO  TEMP. MIN  TEMP. MAX  PRESS. MIN  PRESS. MAX  UMIDITA' MIN  UMIDITA' MAX");
    for(i=startrec; i<=endrec; i++)
     {
      fseek(fp, (long) i * sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      tempmin = rec.temp[0];
      tempmax = rec.temp[0];
      pressmin = rec.press[0];
      pressmax = rec.press[0];
      humidmin = rec.humid[0];
      humidmax = rec.humid[0];
      hourtempmin = 0;
      hourtempmax = 0;
      hourpressmin = 0;
      hourpressmax = 0;
      hourhumidmin = 0;
      hourhumidmax = 0;
      for(j=1; j<24; j++)
       {
	if(tempmin > rec.temp[j])
	 {
	  hourtempmin = j+1;
	  tempmin = rec.temp[j];
	 }
	if(tempmax < rec.temp[j])
	 {
	  hourtempmax = j+1;
	  tempmax = rec.temp[j];
	 }
	if(pressmin > rec.press[j])
	 {
	  hourpressmin = j+1;
	  pressmin = rec.press[j];
	 }
	if(pressmax < rec.press[j])
	 {
	  hourpressmax = j+1;
	  pressmax = rec.press[j];
	 }
	if(humidmin > rec.humid[j])
	 {
	  hourhumidmin = j+1;
	  humidmin = rec.humid[j];
	 }
	if(humidmax < rec.humid[j])
	 {
	  hourhumidmax = j+1;
	  humidmax = rec.humid[j];
	 }
       }
      data_rec(i, &day, &month);
      printf("%d/%d/%4d %d:%d %d:%d %d:%d %d:%d %d:%0.2f %d:%0.2f\n", day, month, atoi(year),
	     hourtempmin, tempmin, hourtempmax, tempmax, hourpressmin, pressmin,
	     hourpressmax, pressmax, hourhumidmin, humidmin, hourhumidmax, humidmax);
     }
    getch();
   }
  fclose(fp);
 }

void graph_min_max_val()
 {
  char buffer[80];
  int i, j;
  FILE *fp;
  int startrec, endrec;
  int startday, startmonth, endday, endmonth;
  char year[5];
  int day, month;
  int tempmin, tempmax, pressmin, pressmax;
  float humidmin, humidmax;
  int gdriver = DETECT, gmode, errorcode; /* variabilil per modalit… grafica */
  float unittemp, unitpress, unithumid; /* unit… di misure (in pixel) dei valori */
  float unitx;	      /* unit… di misura dell'asse x */
  int ord;  	      /* posizione y sullo schermo dell'ordinata */
  int ymin, ymax, oldymin, oldymax;

  printf("Inserisci il giorno iniziale:");
  startday = atoi(gets(buffer));
  printf("Inserisci il mese iniziale:");
  startmonth = atoi(gets(buffer));
  printf("Inserisci il giorno finale:");
  endday = atoi(gets(buffer));
  printf("Inserisci il mese finale:");
  endmonth = atoi(gets(buffer));
  printf("Inserisci l'anno:");
  gets(year);

  if((fp = fopen(year, "rb")) == NULL)
   {
    printf("\n\nErrore apertura file");
    getch();
   }
  else
   {
    if(atoi(year) % 4 == 0)
      set_pos_bisest();
    else
      set_pos_norm();
    startrec = rec_pos(startday, startmonth);
    endrec = rec_pos(endday, endmonth);
    if(startrec < 0 || endrec < 0 || endrec < startrec)
     {
      printf("\n\nDate errate");
      getch();
      return;
     }

    initgraph(&gdriver, &gmode, "graphic"); /* inizializza grafica */
    errorcode = graphresult();
    if (errorcode != grOk)
     {
       printf("\nGraphics error: %s\n", grapherrormsg(errorcode));
       printf("Press any key to halt:");
       getch();
       return;
     }

    unitx = (float) getmaxx() / (endrec - startrec);
    unittemp = (float) getmaxy() / (MAXTEMP - MINTEMP);
    unitpress = (float) getmaxy() / (MAXPRESS - MINPRESS);
    unithumid = (float) getmaxy() / ((MAXHUMID*100) - (MINHUMID*100));

		      /* grafico temperature min e max */
    ord = unittemp * MAXTEMP;

    setcolor(15);
    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    outtextxy(2, ord+2, "0 Cø");
    sprintf(buffer, "%d Cø", MAXTEMP);
    outtextxy(0, 0, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%d Cø", MINTEMP);
    outtextxy(0, getmaxy(), buffer);

    for(i=startrec; i<=endrec; i++)
     {
      fseek(fp, (long) i * sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      tempmin = rec.temp[0];
      tempmax = rec.temp[0];
      for(j=1; j<24; j++)
       {
	if(tempmin > rec.temp[j])
	  tempmin = rec.temp[j];
	if(tempmax < rec.temp[j])
	  tempmax = rec.temp[j];
       }
      if(i == startrec)
       {
	ymin = ord-(tempmin*unittemp);
	ymax = ord-(tempmax*unittemp);
	oldymin = ymin;
	oldymax = ymax;
	setcolor(1);
	line((i-startrec)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(9);
	line((i-startrec)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
      else
       {
	oldymin = ymin;
	oldymax = ymax;
	ymin = ord-(tempmin*unittemp);
	ymax = ord-(tempmax*unittemp);
	setcolor(1);
	line((i-startrec-1)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(9);
	line((i-startrec-1)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
/*
      setcolor(1);
      lineto((i-startrec)*unitx, ord-(tempmin*unittemp));
      setcolor(9);
      lineto((i-startrec)*unitx, ord-(tempmax*unittemp));
*/
     }
    getch();
    cleardevice();
		      /* grafico pressioni min e max */
    ord = getmaxy();

    setcolor(15);
    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    sprintf(buffer, "%d mb", MAXPRESS);
    outtextxy(2, 2, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%d mb", MINPRESS);
    outtextxy(2, getmaxy()-2, buffer);

    for(i=startrec; i<=endrec; i++)
     {
      fseek(fp, (long) i * sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      pressmin = rec.press[0];
      pressmax = rec.press[0];
      for(j=1; j<24; j++)
       {
	if(pressmin > rec.press[j])
	  pressmin = rec.press[j];
	if(pressmax < rec.press[j])
	  pressmax = rec.press[j];
       }
      if(i == startrec)
       {
	ymin = ord-((pressmin-MINPRESS)*unitpress);
	ymax = ord-((pressmax-MINPRESS)*unitpress);
	oldymin = ymin;
	oldymax = ymax;
	setcolor(2);
	line((i-startrec)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(10);
	line((i-startrec)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
      else
       {
	oldymin = ymin;
	oldymax = ymax;
	ymin = ord-((pressmin-MINPRESS)*unitpress);
	ymax = ord-((pressmax-MINPRESS)*unitpress);
	setcolor(2);
	line((i-startrec-1)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(10);
	line((i-startrec-1)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
     }
    getch();
    cleardevice();
		      /* grafico umidit… min e max */
    ord = getmaxy();

    setcolor(15);
    line(0, 0, 0, getmaxy());
    line(0, ord, getmaxx(), ord);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    sprintf(buffer, "%0.2f ", MAXHUMID);
    outtextxy(2, 2, buffer);
    settextjustify(LEFT_TEXT, BOTTOM_TEXT);
    sprintf(buffer, "%0.2f ", MINHUMID);
    outtextxy(2, getmaxy()-2, buffer);

    for(i=startrec; i<=endrec; i++)
     {
      fseek(fp, (long) i * sizeof(rec), 0);
      fread(&rec, sizeof(rec), 1, fp);
      humidmin = rec.humid[0];
      humidmax = rec.humid[0];
      for(j=1; j<24; j++)
       {
	if(humidmin > rec.humid[j])
	  humidmin = rec.humid[j];
	if(humidmax < rec.humid[j])
	  humidmax = rec.humid[j];
       }
      if(i == startrec)
       {
	ymin = ord-(((humidmin*100)-(MINHUMID*100))*unithumid);
	ymax = ord-(((humidmax*100)-(MINHUMID*100))*unithumid);
	oldymin = ymin;
	oldymax = ymax;
	setcolor(3);
	line((i-startrec)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(11);
	line((i-startrec)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
      else
       {
	oldymin = ymin;
	oldymax = ymax;
	ymin = ord-(((humidmin*100)-(MINHUMID*100))*unithumid);
	ymax = ord-(((humidmax*100)-(MINHUMID*100))*unithumid);
	setcolor(3);
	line((i-startrec-1)*unitx, oldymin, (i-startrec)*unitx, ymin);
	setcolor(11);
	line((i-startrec-1)*unitx, oldymax, (i-startrec)*unitx, ymax);
       }
     }
    getch();
    cleardevice();
   }
  fclose(fp);
  closegraph();
 }

void mask()
 {
  printf("PROGRAMMA METEO  Ver 0.99 - Versione Test -\n\n");
  printf("1. Valori metereologici di un giorno\n");
  printf("2. Grafico dei valori metereologici di un giorno\n");
  printf("3. Valori massimi e minimi di un intervallo\n");
  printf("4. Grafico dei valori massimi e minimi di un intervallo\n");
  printf("5. Uscita dal programma\n\n");
 }

int rec_pos(int day, int month)
 {
  int rec;   /* numero del record */
  int ctrl;  /* controllo */

  ctrl = pos[month] - pos[month-1];  /* controlla se la data Š corretta */
  if(day > ctrl || month > 12)
    return -1;

  rec = pos[month-1] + day - 1;
  return(rec);
 }

void data_rec(int record, int *day, int *month)
 {
  int i;
  for(i=0; i<13; i++)
    if(pos[i] <= record && record <= pos[i+1])
     {
      *month = i + 1;
      *day = record % pos[i] + 1;
     }
 }

void make_file()
 {
  FILE *fp;
  struct RECORD example;
  int i, j;

  randomize();
  fp = fopen("1995", "wb");

    i=0;
    for(j=0; j<24; j++)
     {
      example.temp[j] = 55-j;
      example.press[j] = 1050-j;
      example.humid[j] = 1.00;
     }
    fseek(fp, (long) i * sizeof(example), 0);
    fwrite(&example, sizeof(example), 1, fp);

  for(i=1; i<365; i++)
   {
    for(j=0; j<24; j++)
     {
      example.temp[j] = rand() % 76 - 20;
      example.press[j] = rand() % 301 + 750;
      example.humid[j] = (float) 9 / (rand() % 100 + 9);
     }
    fseek(fp, (long) i * sizeof(example), 0);
    fwrite(&example, sizeof(example), 1, fp);
   }
  fclose(fp);
 }