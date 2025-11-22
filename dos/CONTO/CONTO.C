/*
 * File : CONTO.C
 *
 *                PROGETTO DI LABORATORIO DI INFORMATICA
 *
 *                               CONTO
 *
 *                            Anno 1997/98
 *
 *                           Realizzato da :
 *
 *			 Giovanni XXXX mat.56/xxxxxxx
 *
 *			 Giuseppe XXXX mat.56/xxxxxxx
 *
 *                      Coordinatore : prof. Esposito
 */

#include <stdio.h>
#include <conio.h>
#include <graphics.h>

#include "conto.h"
#include "io.h"
#include "grafica.h"

void main(void)
{
   char scelta;

   InizializzaGrafica();

   while(scelta != '5') {
       Menu();
       scelta = getch();
       switch(scelta) {
	    case '1' : AperturaConto();
		       break;
	    case '2' : DepositoSoldi();
		       break;
	    case '3' : PrelievoSoldi();
		       break;
	    case '4' : EstrattoConto();
       }
   }

   closegraph();
}

/*
 * Funzione : AperturaConto
 * La procedura chiede inizialmente con quanti soldi vuole aprire il nuovo
 * cliente vuole aprire il suo conto, se la cifra supera il milione allora
 * viene chiesto di inserire i propri dati personali e di scegliere una
 * password. Quindi le informazioni vengono salvate nei file del programma.
 */

void AperturaConto(void)
{
    Dati_Persona dato;

    cleardevice();

    setfillstyle(1, 1);   /* sfondo iniziale */
    floodfill(1, 1, 1);

    Titolo("Apertura Nuovo Conto");
    setcolor(14);
    settextstyle(DEFAULT_FONT, 0, 0);
    outtextxy(20, 130, "Con quanti soldi vuole aprire il suo nuovo conto corrente ? ");
    dato.saldo = InserisciSoldi();
    if(dato.saldo < 1000000) {
	setcolor(4);
	outtextxy(20, 178, "Spiacente, somma esigua per aprire un conto ! ");
	getch();
	return;
    }
    setcolor(4);
    outtextxy(20, 178, "Siamo lieti di averla come nostro cliente, prego inserisca i suoi dati ! ");
    StampaScheda();
    gotoxy(14, 14); gets(dato.cognome);
    gotoxy(44, 14); gets(dato.nome);
    gotoxy(16, 16); gets(dato.indirizzo);
    gotoxy(47, 16); gets(dato.citta);
    gotoxy(75, 16); gets(dato.prov);
    gotoxy(18, 18); gets(dato.data);
    gotoxy(48, 18); gets(dato.telefono);
    gotoxy(15, 20); GetPassword(dato.codice);
    Inserisci_dati(dato);
    AggiungiEstratto(dato.cognome, dato.nome, 0, dato.saldo);
    setcolor(5);
    outtextxy(20, 340, "Le Š stata assegnata la password ! Grazie e arrivederci !");
    getch();
}

/*
 * Funzione : DepositoSoldi
 * La procedura chiede prima di inserire la propria password personale,
 * quindi se la password Š esatta vengono visualizzati i dati del cliente e
 * poi viene chiesto di inserire quanti soldi vuole depositare. Alla fine
 * le informazioni vengono salvate nei file del programma.
 */

void DepositoSoldi(void)
{
    FILE *fp;
    Dati_Persona dato;
    int pos;
    char str[80];
    long deposito;

    cleardevice();

    setfillstyle(1, 1);   /* sfondo iniziale */
    floodfill(1, 1, 1);


    fp = fopen("CONTO.MIO", "rb+");
    if(fp == NULL) {
       setcolor(4);
       settextstyle(DEFAULT_FONT, 0, 0);
       outtextxy(20, 20, "File dei clienti non trovato !");
       getch();
       return;
    }

    Titolo("Deposito Denaro");
    StampaScheda();
    setcolor(5);
    outtextxy(20, 340, "Prego inserisca la password personale !");
    gotoxy(15, 20); GetPassword(dato.codice);
    pos = Ricerca(dato.codice, fp);
    if(pos == -1) {
       outtextxy(20, 355, "Spiacente la password Š inesatta !");
       getch();
       return;
    }

    dato = LeggiRecord(pos, fp);

    gotoxy(14, 14); printf("%s", dato.cognome);
    gotoxy(44, 14); printf("%s", dato.nome);
    gotoxy(16, 16); printf("%s", dato.indirizzo);
    gotoxy(47, 16); printf("%s", dato.citta);
    gotoxy(75, 16); printf("%s", dato.prov);
    gotoxy(18, 18); printf("%s", dato.data);
    gotoxy(48, 18); printf("%s", dato.telefono);

    setcolor(14);
    sprintf(str, "Lei ha %ld œ in banca, quanto denaro vuole depositare ?", dato.saldo);
    outtextxy(20, 130, str);
    deposito = InserisciSoldi();
    AggiungiEstratto(dato.cognome, dato.nome, dato.saldo, deposito);
    dato.saldo += deposito;
    setcolor(4);
    sprintf(str, "Lei ora ha %ld œ in banca, grazie e arrivederci !", dato.saldo);
    outtextxy(20, 178, str);

    ScriviRecord(dato, pos, fp);
    fclose(fp);

    getch();
}

/*
 * Funzione : PrelievoSoldi
 * La procedura chiede prima di inserire la propria password personale,
 * quindi se la password Š esatta vengono visualizzati i dati del cliente e
 * poi viene chiesto di inserire quanti soldi vuole prelevare. Alla fine
 * le informazioni vengono salvate nei file del programma.
 */

void PrelievoSoldi(void)
{
    FILE *fp;
    Dati_Persona dato;
    int pos;
    char str[80];
    long prelievo;

    cleardevice();

    setfillstyle(1, 1);   /* sfondo iniziale */
    floodfill(1, 1, 1);

    fp = fopen("CONTO.MIO", "rb+");
    if(fp == NULL) {
       setcolor(4);
       settextstyle(DEFAULT_FONT, 0, 0);
       outtextxy(20, 20, "File dei clienti non trovato !");
       getch();
       return;
    }

    Titolo("Prelievo Denaro");
    StampaScheda();
    setcolor(5);
    outtextxy(20, 340, "Prego inserisca la password personale !");
    gotoxy(15, 20); GetPassword(dato.codice);
    pos = Ricerca(dato.codice, fp);
    if(pos == -1) {
       outtextxy(20, 355, "Spiacente la password Š inesatta !");
       getch();
       return;
    }

    dato = LeggiRecord(pos, fp);

    gotoxy(14, 14); printf("%s", dato.cognome);
    gotoxy(44, 14); printf("%s", dato.nome);
    gotoxy(16, 16); printf("%s", dato.indirizzo);
    gotoxy(47, 16); printf("%s", dato.citta);
    gotoxy(75, 16); printf("%s", dato.prov);
    gotoxy(18, 18); printf("%s", dato.data);
    gotoxy(48, 18); printf("%s", dato.telefono);

    setcolor(14);
    sprintf(str, "Lei ha %ld œ in banca, quanto denaro vuole prelevare ?", dato.saldo);
    outtextxy(20, 130, str);
    prelievo = InserisciSoldi();
    setcolor(4);
    if(prelievo < dato.saldo) {
       AggiungiEstratto(dato.cognome, dato.nome, dato.saldo, -prelievo);
       dato.saldo -= prelievo;
       sprintf(str, "Lei ora ha %ld œ in banca, grazie e arrivederci !", dato.saldo);
       outtextxy(20, 178, str);
       ScriviRecord(dato, pos, fp);
    } else {
       outtextxy(20, 178, "Lei non pu• prelevare una tale quantita di denaro !");
    }

    fclose(fp);
    getch();
}

/*
 * Funzione : EstrattoConto
 * La procedura chiede prima di inserire la propria password personale,
 * quindi se la password Š esatta viene fatta una ricerca sequenziale sul
 * file contenti gli estratto conto dei vari clienti per visualizzare il
 * proprio estratto conto.
 */

void EstrattoConto(void)
{
    FILE *fp, *fr;
    Dati_Persona dato;
    Operazione op;
    int pos;
    int i = 0, j = 0;
    char str[40];

    cleardevice();

    setfillstyle(1, 1);   /* sfondo iniziale */
    floodfill(1, 1, 1);


    fp = fopen("CONTO.MIO", "rb");
    fr = fopen("ESTRATTO.CNT", "rb");
    if(fr == NULL || fp == NULL) {
       setcolor(4);
       settextstyle(DEFAULT_FONT, 0, 0);
       outtextxy(20, 20, "File degli estratto conto o dei clienti non trovato !");
       getch();
       return;
    }

    Titolo("Estratto Conto");
    settextstyle(DEFAULT_FONT, 0, 0);
    setcolor(4);
    outtextxy(20, 125, "Inserisca la sua password !");
    setcolor(15);
    outtextxy(20, 148, "Password : ");
    Finestrina(14, 10, 10);
    GetPassword(dato.codice);
    pos = Ricerca(dato.codice, fp);
    if(pos == -1) {
       setcolor(4);
       outtextxy(20, 170, "Spiacente la password Š inesatta !");
       getch();
       return;
    }

    dato = LeggiRecord(pos, fp);
    sprintf(str, "Cliente : %s %s", dato.cognome, dato.nome);
    setcolor(2);
    outtextxy(20, 170, str);
    setcolor(14);
    outtextxy(20, 190, "Giorno  Mese  Anno  Saldo          Prelievo o Deposito");

    setcolor(15);
    while(!feof(fr)) {
       if (!feof(fr)) {
	  fseek(fr, i*sizeof(Operazione), 0);
	  fread(&op, sizeof(Operazione), 1, fr);
	  if((strcmp(op.cognome, dato.cognome) == 0) &&
	     (strcmp(op.nome, dato.nome) == 0)) {
	       sprintf(str, "%-8d%-6d%-6d%-15ld%ld", op.giorno, op.mese,
						   op.anno, op.nuovo_saldo,
						   op.soldi);
	       outtextxy(20, 205+(j*15), str);
	       j++;
	       if(j == 14) {
		 j = 0;
		 outtextxy(20, 430, "Premere un tasto per continuare");
		 getch();
		 setfillstyle(1, 1);
		 bar(15, 200, 639, 479);
	       }
	  }
	  i++;
       }
   }
   fclose(fp);
   fclose(fr);
   getch();
}