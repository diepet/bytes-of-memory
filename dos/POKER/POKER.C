/*
 * File : POKER.C
 *
 *                   CORSO DI LABORATORIO DI INFOMATICA I
 *                   a.a 1996/97         Prof. D. Parente
 *
 *                 PROGETTO DI LABORATORIO : Poker Ver 1.0
 *                             realizzato da :
 *
 *                     ACIERNO FEDERICA  mat. 56/01140
 *                     PETTISANI DIEGO   mat. 56/100142
 *                     RAMUNDO FELICIA   mat. 56/100008
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include "mazzo.h"
#include "punti.h"
#include "carte.h"
#include "computer.h"
#include "grafica.h"
#include "input.h"
#include "presenta.h"

/*
 * COSTANTI
 * --------
 * Valori indicanti i giocatori
 */

#define UOMO 0
#define CPU 1

/*
 * COSTANTI
 * --------
 * Indicano la puntata iniziale e numero massimo di rilanci.
 */

#define PUNTATA_INIZIALE 50
#define NUM_MAX_RILANCI 3

/* Variabili globali */

Carta mazzo[32];       /* Carte del mazzo del gioco e indice del mazzo */
int top;

Carta uomo[5], cpu[5]; /* Carte del giocatore umano e del computer */

int piatto = 0;        /* Valore del piatto */

char nome[16];         /* Nome del giocatore umano */
int soldi_uomo, soldi_cpu;  /* Soldi del giocatore umano e del computer */
int posta;             /* Quantit… di denaro con cui si inizia */

int mazziere = CPU;    /* Distributore delle carte (inizialmente la cpu) */
int apritore;          /* Indica quale giocatore apre il gioco */
int apertura;          /* Valore dell'apertura */

bool bluff = FALSE;    /* Indica se il computer sta bluffando o meno */

/*
 * Funzione : InserisciValoriGioco
 * Uso : if(InserisciValoriGioco()) ...
 * La funzione chiede il nome e i soldi iniziali del giocatore.
 * Restituisce valore FALSE se scegliamo di non inserire uno dei due
 * parametri del gioco.
 */

bool InserisciValoriGioco(void);

/*
 * Funzione : IniziaPartita
 * Uso : IniziaPartita();
 * Questa funzione incomincia una partita.
 */

void IniziaPartita(void);

/*
 * Funzione : DistribuisciCarte
 * Uso : DistribuisciCarte();
 * Questa funzione distribuisce le carte al computer e al giocatore.
 */

void DistribuisciCarte(void);

/*
 * Funzione : ApronoGioco
 * Uso : if(ApronoGioco(apertura_min))...
 * Questa funzione restituisce valore TRUE se il computer o il giocatore
 * sceglie di aprire il gioco.
 */

bool ApronoGioco(int apertura_min);

/*
 * Funzione : DecisioneAperturaUomo
 * Uso : if(DecisioneAperturaUomo())...
 * Questa funzione domanda al giocatore se vuole aprire, e restituisce valore
 * TRUE se il giocatore sceglie di aprire.
 */

bool DecisioneAperturaUomo(void);

/*
 * Funzione : DecisioneAperturaCpu
 * Uso : if(DecisioneAperturaCpu())...
 * Questa funzione controlla se il computer pu• aprire e restituisce valore
 * TRUE se sceglie di aprire.
 */

bool DecisioneAperturaCpu(int apertura_min);

/*
 * Funzione : VisualizzaAperturaMinima
 * Uso : VisualizzaAperturaMinima(apertura_min);
 * Questa funzione visualizza sullo schermo l'apertura minima della mano
 * del gioco.
 */

void VisualizzaAperturaMinima(int apertura_min);

/*
 * Funzione : UomoContinua
 * Uso : if(UomoContinua())...
 * Questa funzione restituisce valore TRUE se il giocatore vuole continuare a
 * giocare dopo l'apertura del computer.
 */

bool UomoContinua(void);

/*
 * Funzione : CpuContinua
 * Uso : if(CpuContinua())...
 * Questa funzione restituisce valore TRUE se il computer vuole continuare a
 * giocare dopo l'apertura del giocatore.
 */

bool CpuContinua(void);

/*
 * Funzione : SceltaCarte
 * Uso : SceltaCarte();
 * Questa funzione fa scegliere le carte al giocatore e al computer.
 */

void SceltaCarte(void);

/*
 * Funzione : ScopronoCarte
 * Uso : if(ScopronoCarte())...
 * La funzione restituisce valore TRUE se il giocatore e il computer scoprono
 * le carte.
 */

bool ScopronoCarte(void);

/*
 * Funzione : StampaVincitore
 * Uso : StampaVincitore();
 * Questa funzione stampa il vincitore della mano.
 */

void StampaVincitore(void);

/*
 * Funzione : DecidiRilancio
 * Uso : n = DecidiRilancio();
 * Questa funzione permette di scegliere il rilancio del giocatore.
 */

int DecidiRilancio(void);

/*
 * Funzione : DecidiBluff
 * Uso : if(DecidiBluff(soldi, posta))...
 * Questa funzione restituisce valore TRUE se il computer sceglie di fare il
 * bluff.
 */

bool DecidiBluff(void);

/*
 * Funzione principale
 */

void main()
{
   char scelta;

   InizializzaGraficaGioco();
   Presentazione();
   while(TRUE) {
       StampaMenu();
       scelta = PremiTasto('1', '4');
       switch(scelta) {
	   case '1' : if(InserisciValoriGioco())
			   IniziaPartita();
		      break;
	   case '2' : Istruzioni();
		      break;
	   case '3' : Presentazione();
		      break;
	   case '4' : closegraph();
		      exit(0);
       }
   }
}

/*
 * Funzione : InserisciValoriGioco
 * La funzione chiede prima di inserire il nome del giocatore, se inseriamo
 * una stringa vuota poniamo il nome del giocatore uguale a GIOCATORE.
 * Quindi chiede di inserire la posta del gioco.
 * Se uno di questi valori non viene inseriro la funzione restituisce FALSE
 * altrimenti TRUE.
 */

bool InserisciValoriGioco()
{
     StampaFinestra();
     if(!InserisciNome(135, 305, nome, 15))
	 return(FALSE);
     if(nome[0] == '\0')  strcpy(nome, "GIOCATORE");

     StampaMessaggioFinestra();
     posta = soldi_cpu = soldi_uomo = InserisciNumero(160, 415, 1000, 5000, 500);
     if(soldi_uomo == 0)
	 return(FALSE);

     return(TRUE);
}

/*
 * Funzione : IniziaPartita
 * La funzione incomincia una partita. Dopo aver inizializzato il mazzo,
 * incomincia il gioco che non termina finchŠ i giocatori non perdono tutti
 * i soldi o l'utente sceglie di uscire.
 */

void IniziaPartita(void)
{
    int apertura_min = JACK;  /* apertura minima */
    char ch;
    char scelta;


    InizializzaMazzoPoker(mazzo);

    while(ch != ESC && soldi_cpu > 0 && soldi_uomo > 0) {
       StampaTavolo();
       StampaSacco();

       bluff = FALSE;

       soldi_uomo -= PUNTATA_INIZIALE;
       soldi_cpu -= PUNTATA_INIZIALE;
       piatto += (PUNTATA_INIZIALE * 2);
       StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);

       DistribuisciCarte();

       if(ApronoGioco(apertura_min)) {
	  StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);
	  if((apritore == CPU && UomoContinua()) ||
	     (apritore == UOMO && CpuContinua())) {
		 StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);
		 SceltaCarte();
		 if(ScopronoCarte()) {
		     StampaVincitore();
		 }
	  }
	  apertura_min = JACK;
       } else {
	  if(apertura_min != ASSO) apertura_min++;
       }

       if(mazziere == CPU) mazziere = UOMO;
       else mazziere = CPU;
       StampaMessaggio("Premi un tasto (ESC per uscire)");
       ch = getch();
    }

    /* se uno dei due giocatori ha perso tutti i soldi stampa */
    /* un messaggio finale                                    */
    if(soldi_uomo <= 0) {
       StampaMessaggioSconfitta();
    }
    if(soldi_cpu <= 0) {
       StampaMessaggioVittoria();
    }
}

/*
 * Funzione : DistribuisciCarte
 * La funzione distribuisce le carte ad entrambi i giocatori e le ordina.
 */

void DistribuisciCarte(void)
{
    int i;

    top = 31;
    MischiaMazzo(mazzo, 32);
    InizializzaGiocatore(uomo, 5);
    InizializzaGiocatore(cpu, 5);
    DaiCarte(mazzo, uomo, 5, &top);
    DaiCarte(mazzo, cpu, 5, &top);
    OrdinaCarte(uomo, 5);
    OrdinaCarte(cpu, 5);
    StampaMessaggio("Premi un tasto per scoprire le carte");
    getch();
    for(i=0; i<5; i++)  {
	   StampaCarta(20 + (120 * i) , 315, uomo[i]);
    }
}

/*
 * Funzione : ApronoGioco
 * Questa funzione controlla se uno due giocatori apre la mano.
 * Se il mazziere Š il computer la funzione controlla prima il giocatore
 * umano altrimenti controlla prima il computer.
 */

bool ApronoGioco(int apertura_min)
{
    char ch;

    if(mazziere == CPU) {
	  if(PuoAprire(SommaPunti(uomo), apertura_min)) {
	       if(DecisioneAperturaUomo()) {
		    return(TRUE);
	       } else {
		    if(DecisioneAperturaCpu(apertura_min)) {
			return(TRUE);
		    } else {
		       StampaMessaggio("Io non apro");
		       getch();
		       StampaMessaggio("Non apre nessuno");
		       getch();
		    }
	       }
	  } else {
	       VisualizzaAperturaMinima(apertura_min);
	       if(DecisioneAperturaCpu(apertura_min)) {
		   return(TRUE);
	       } else {
		   StampaMessaggio("Io non apro");
		   getch();
		   StampaMessaggio("Non apre nessuno");
		   getch();
	       }
	  }
    } else {
	  if(DecisioneAperturaCpu(apertura_min)) {
	      return(TRUE);
	  } else {
	       StampaMessaggio("Io non apro");
	       getch();
	       if(PuoAprire(SommaPunti(uomo), apertura_min)) {
		   if(DecisioneAperturaUomo()) {
			return(TRUE);
		   } else {
			StampaMessaggio("Non apre nessuno");
			getch();
		   }
	       } else {
		   VisualizzaAperturaMinima(apertura_min);
		   StampaMessaggio("Non apre nessuno");
		   getch();
	       }
	  }
   }

   return(FALSE);
}

/*
 * Funzione : DecisioneAperturaUomo
 * Questa funzione prima domanda al giocatore umano se vuole aprire, quindi
 * sceglie di quanto vuole aprire e restituisce TRUE se apre altrimenti
 * restituisce FALSE.
 */

bool DecisioneAperturaUomo(void)
{
     char ch;

     StampaMessaggio("Vuoi Aprire (S/N) ?");
     while(ch != 's' && ch != 'S' && ch != 'n' && ch != 'N')
	 ch = getch();

     if(ch == 's' || ch == 'S') {
	  StampaMessaggio("Di quanto vuoi aprire ?");
	  StampaFinestraInput();
	  apertura = InserisciNumero(320, 155, 50, MAX_PUNTATA, 50);
	  StampaSoldi(apertura / 50);
	  CancellaFinestraInput();
	  apritore = UOMO;
	  soldi_uomo -= apertura;
	  piatto += apertura;
	  return(TRUE);
     }

     return(FALSE);
}

/*
 * Funzione : DecisioneAperturaCpu
 * La funzione controlla se il computer pu• aprire e di quanto apre.
 * Se puo aprire controlla anche se vuole bluffare.
 */

bool DecisioneAperturaCpu(int apertura_min)
{
     char msg[40];

     if(PuoAprire(SommaPunti(cpu), apertura_min)) {
	  bluff = DecidiBluff();
	  apertura = DecidiApertura(SommaPunti(cpu), bluff);
	  sprintf(msg, "Io apro di : %d $", apertura);
	  StampaMessaggio(msg);
	  getch();
	  apritore = CPU;
	  soldi_cpu -= apertura;
	  piatto += apertura;
	  return(TRUE);
     }

     return(FALSE);
}

/*
 * Funzione : VisualizzaAperturaMinima
 * Secondo il valore di apertura_min stampa un messaggio in cui indica
 * l'apertura minima.
 */

void VisualizzaAperturaMinima(int apertura_min)
{
   switch(apertura_min) {
       case JACK  : StampaMessaggio("Apertura minima ai Jack !");
		    break;
       case QUEEN : StampaMessaggio("Apertura minima alle Regine !");
		    break;
       case KING  : StampaMessaggio("Apertura minima ai Re !");
		    break;
       default    : StampaMessaggio("Apertura minima all'Asso !");
   }
   getch();
}


/*
 * Funzione : UomoContinua
 * Uso : if(UomoContinua())...
 * Dopo che il computer sceglie di aprire, questa funzione controlla se il
 * giocatore umano vuole continuare a giocare scegliendo di cambiare le
 * carte e mettere i soldi dell'apertura, oppure di rilanciare altri soldi
 * (in questi due casi restituisce TRUE) o di abbandonare (restituisce FALSE).
 */

bool UomoContinua(void)
{
    char scelta;
    int rilancio;

    StampaMessaggio("1.Cambi Carte - 2.Rilanci - 3.Abbandoni");

    scelta = PremiTasto('1', '3');
    switch(scelta) {
	   case '1' : soldi_uomo -= apertura;
		      piatto += apertura;
		      StampaInfoGiocatori(nome, soldi_uomo,
					  soldi_cpu, piatto);
		      return(TRUE);
	   case '2' : StampaMessaggio("Di quanto vuoi rilanciare ?");
		      StampaFinestraInput();
		      rilancio = InserisciNumero(320, 155, 50, MAX_PUNTATA, 50);
		      StampaSoldi(rilancio / 50);
		      CancellaFinestraInput();
		      soldi_uomo -= (apertura + rilancio);
		      piatto += (apertura + rilancio);

		      soldi_cpu -= rilancio;
		      piatto += rilancio;

		      StampaInfoGiocatori(nome, soldi_uomo,
					  soldi_cpu, piatto);
		      return(TRUE);
	   case '3' : soldi_cpu += piatto;
		      piatto = 0;
		      StampaMessaggio("Vinco io");
		      getch();
    }
    return(FALSE);
}

/*
 * Funzione : CpuContinua
 * Uso : if(CpuContinua())...
 * Dopo che il giocatore umano sceglie di aprire, questa funzione controlla
 * se il giocatore guidato dal computer vuole continuare a giocare puntando
 * i soldi dell'apertura (restituisce TRUE) o se abbandonare il gioco
 * (restituisce FALSE).
 */

bool CpuContinua(void)
{
     Punteggio x = SommaPunti(cpu);

     if((x.punto == P_NIENTE) && !(QuattroQuintiColore(cpu))
	&& !(QuattroQuintiScala(cpu))) {
	   soldi_uomo += piatto;
	   piatto = 0;
	   StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);
	   StampaMessaggio("Non continuo, vinci tu !");
	   getch();
	   return(FALSE);
     }

     soldi_cpu -= apertura;
     piatto += apertura;
     return(TRUE);
}

/*
 * Funzione : SceltaCarte
 * Uso : SceltaCarte();
 * Questa funzione fa scegliere le carte da cambiare ad entrambi i giocatori.
 * Se il mazziere Š il computer viene chiesto prima al giocatore umano di
 * cambiare le carte altrimenti viene chiesto prima al computer.
 * Prima di cambiare le carte controlla se il computer vuole bluffare.
 */

void SceltaCarte(void)
{
    int i;
    int n;
    char msg[20];

    bluff = DecidiBluff();
    if(mazziere == CPU) {
	  StampaMessaggio("Premi i tasti da 1 a 5 per cambiare le carte");
	  n = CambiaCarte(uomo);
	  DaiCarte(mazzo, uomo, n, &top);
	  OrdinaCarte(uomo, 5);
	  setfillstyle(1, 2);
	  bar(0, 300, 639, 479); /* cancella le carte precedenti */
	  for(i=0; i<5; i++)  {
	       StampaCarta(20 + (120 * i) , 315, uomo[i]);
	  }
	  n = CambiaCarteComputer(cpu, bluff);
	  DaiCarte(mazzo, cpu, n, &top);
	  OrdinaCarte(cpu, 5);
	  if(n == 0)
	     sprintf(msg, "Io sono servito !");
	  else if(n == 1)
	     sprintf(msg, "Io cambio 1 carta");
	  else
	     sprintf(msg, "Io cambio %d carte", n);
	  StampaMessaggio(msg);
	  getch();
    } else {
	  n = CambiaCarteComputer(cpu, bluff);
	  DaiCarte(mazzo, cpu, n, &top);
	  OrdinaCarte(cpu, 5);
	  if(n == 0)
	     sprintf(msg, "Io sono servito !");
	  else if(n == 1)
	     sprintf(msg, "Io cambio 1 carta");
	  else
	     sprintf(msg, "Io cambio %d carte", n);
	  StampaMessaggio(msg);
	  getch();
	  StampaMessaggio("Premi i tasti da 1 a 5 per cambiare le carte");
	  n = CambiaCarte(uomo);
	  DaiCarte(mazzo, uomo, n, &top);
	  OrdinaCarte(uomo, 5);
	  setfillstyle(1, 2);
	  bar(0, 300, 639, 479); /* cancella le carte precedenti */
	  for(i=0; i<5; i++)  {
	       StampaCarta(20 + (120 * i) , 315, uomo[i]);
	  }
    }
}

/*
 * Funzione : ScopronoCarte
 * Uso : if(ScopronoCarte())...
 * Dopo aver che entrambi i giocatori hanno cambiato le carte, questa
 * funzione gestisce la fase successiva (quella del rilancio).
 * Chi apre il gioco sceglie inizialmente cosa fare.
 * Se entrambi i giocatori scelgono di scoprire le carte la funzione
 * restituir… valore TRUE, invece se uno dei due giocatori si ritira oppure
 * se entrambi i giocatori scelgono 'Parola' (quindi le carte non vengono
 * scoperte) la funzione restituir… valore FALSE.
 * I giocatori possono essere fare un numero massimo di rilanci uguale
 * a NUM_MAX_RILANCI.
 */

bool ScopronoCarte(void)
{
    int rilancio;
    int num_rilanci = 0;
    char scelta;
    char msg[40];
    bool accettacpu = TRUE;   /* assume valore falso se la cpu non accetta
				 parola o chip */

    bluff = DecidiBluff();
    if(apritore == CPU) {
       switch(DecisioneInizialeCpu(SommaPunti(cpu), bluff)) {
		case CHIP : StampaMessaggio("Chip ?");
			    getch();
			    StampaMessaggio("1.Chip - 2.Rilancio");
			    scelta = PremiTasto('1', '2');
			    switch(scelta) {
				     case '1' : return(TRUE);
				     case '2' : rilancio = DecidiRilancio();
			    }
			    break;
	      case PAROLA : StampaMessaggio("Parola ?");
			    getch();
			    StampaMessaggio("1.Parola - 2.Rilancio");
			    scelta = PremiTasto('1', '2');
			    switch(scelta) {
				     case '1' : return(FALSE);
				     case '2' : rilancio = DecidiRilancio();
			    }
			    break;
	    case RILANCIO : rilancio = RilancioComputer(SommaPunti(cpu),
							bluff);
			    soldi_cpu -= rilancio;
			    piatto += rilancio;
			    StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu,
						piatto);
			    sprintf(msg, "Rilancio di %d $", rilancio);
			    StampaMessaggio(msg);
			    getch();
			    StampaMessaggio("1.Vedi - 2.Rilancio - 3.Abbandoni");
			    scelta = PremiTasto('1', '3');
			    switch(scelta) {
				     case '1' : soldi_uomo -= rilancio;
						piatto += rilancio;
						return(TRUE);
				     case '2' : soldi_uomo -= rilancio;
						piatto += rilancio;
						rilancio = DecidiRilancio();
						soldi_uomo -= rilancio;
						piatto += rilancio;
						break;
				     case '3' : soldi_cpu += piatto;
						piatto = 0;
						StampaMessaggio("Vinco io");
						getch();
						return(FALSE);
			    }
			    break;
       }
    } else {
       StampaMessaggio("1.Rilancio - 2.Parola - 3.Chip");
       scelta = PremiTasto('1', '3');
       switch(scelta) {
	   case '1' : rilancio = DecidiRilancio();
		      soldi_uomo -= rilancio;
		      piatto += rilancio;
		      break;
	   case '2' : if(RispondeParolaCpu(SommaPunti(cpu), bluff)) {
			  StampaMessaggio("Parola anche io");
			  getch();
			  return(FALSE);
		      } else accettacpu = FALSE;
		      break;
	   case '3' : if(RispondeChipCpu(SommaPunti(cpu), bluff)) {
			  StampaMessaggio("Chip anche io");
			  getch();
			  return(TRUE);
		      } else accettacpu = FALSE;
       }
    }

    /* se la cpu non accetta 'Parola' o 'Chip' del giocatore umano */
    if(!accettacpu) {
	 rilancio = RilancioComputer(SommaPunti(cpu), bluff);
	 soldi_cpu -= rilancio;
	 piatto += rilancio;
	 StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);
	 sprintf(msg, "Rilancio di %d $", rilancio);
	 StampaMessaggio(msg);
	 getch();
	 StampaMessaggio("1.Vedi - 2.Rilancio - 3.Abbandoni");
	 scelta = PremiTasto('1', '3');
	 switch(scelta) {
	       case '1' : soldi_uomo -= rilancio;
			  piatto += rilancio;
			  return(TRUE);
	       case '2' : soldi_uomo -= rilancio;
			  piatto += rilancio;
			  rilancio = DecidiRilancio();
			  soldi_uomo -= rilancio;
			  piatto += rilancio;
			  break;
	       case '3' : soldi_cpu += piatto;
			  piatto = 0;
			  StampaMessaggio("Vinco io");
			  return(FALSE);
	 }
	 num_rilanci++;
    }

    while(num_rilanci < NUM_MAX_RILANCI) {
	  switch(DecisioneCpu(SommaPunti(cpu), bluff, piatto)) {
		  case PASSO : soldi_uomo += piatto;
			       piatto = 0;
			       StampaInfoGiocatori(nome, soldi_uomo,
						   soldi_cpu, piatto);
			       StampaMessaggio("Mi ritiro, vinci tu !");
			       getch();
			       return(FALSE);
		  case VEDO  : soldi_cpu -= rilancio;
			       piatto += rilancio;
			       StampaInfoGiocatori(nome, soldi_uomo,
						   soldi_cpu, piatto);
			       StampaMessaggio("Vedo !");
			       getch();
			       return(TRUE);
	       case RILANCIO : soldi_cpu -= rilancio;
			       piatto += rilancio;
			       rilancio = RilancioComputer(SommaPunti(cpu),
							   bluff);
			       soldi_cpu -= rilancio;
			       piatto += rilancio;
			       StampaInfoGiocatori(nome, soldi_uomo,
						   soldi_cpu, piatto);
			       sprintf(msg, "Rilancio di %d $", rilancio);
			       StampaMessaggio(msg);
			       getch();
			       StampaMessaggio("1.Vedi - 2.Rilancio - 3.Abbandoni");
			       scelta = PremiTasto('1', '3');
			       switch(scelta) {
				     case '1' : soldi_uomo -= rilancio;
						piatto += rilancio;
						return(TRUE);
				     case '2' : soldi_uomo -= rilancio;
						piatto += rilancio;
						rilancio = DecidiRilancio();
						soldi_uomo -= rilancio;
						piatto += rilancio;
						break;
				     case '3' : soldi_cpu += piatto;
						piatto = 0;
						StampaMessaggio("Vinco io");
						return(FALSE);
			       }
			       num_rilanci++;
	  }
     }
     soldi_cpu -= rilancio;
     piatto += rilancio;
     StampaInfoGiocatori(nome, soldi_uomo, soldi_cpu, piatto);
     return(TRUE);
}

/*
 * Funzione : StampaVincitore
 * Questa funzione prima cancella le carte del computer sul tavolo e le
 * scritte in alto lo schermo per visualizzare le carte del computer scoperte,
 * quindi verifica quale giocatore vince e stampa il vincitore.
 */

void StampaVincitore(void)
{
    int i;

    setfillstyle(1, 2);      /* cancella le carte sul tavolo */
    bar(301, 181, 649, 245);
    setfillstyle(1, 0);      /* cancella le scritte in alto lo schermo */
    bar(0, 0, 649, 179);

    for(i=0; i<5; i++)  {   /* scopre le carte della cpu in alto lo schermo */
       StampaCarta(20 + (120 * i) , 15, cpu[i]);
    }

    /* stampa il vincitore */
    if(Vincitore(SommaPunti(uomo), SommaPunti(cpu))) {
	 StampaMessaggio("Hai vinto !");
	 soldi_uomo += piatto;
	 piatto = 0;
    } else {
	 StampaMessaggio("Hai perso !");
	 soldi_cpu += piatto;
	 piatto = 0;
    }
    getch();
}

/*
 * Funzione : DecidiRilancio
 * Uso : n = DecidiRilancio();
 * La funzione stampa una finestrina in cui appare la quantit… di dollari
 * che il giocatore umano vuole rilanciare, dopo aver scelto il rilancio
 * cancella la finestrina e restituisce il valore del rilancio.
 */

int DecidiRilancio(void)
{
     int rilancio;

     StampaMessaggio("Di quanto vuoi rilanciare ?");
     StampaFinestraInput();
     rilancio = InserisciNumero(320, 155, 50, MAX_PUNTATA, 50);
     StampaSoldi(rilancio / 50);
     CancellaFinestraInput();
     return(rilancio);
}

/*
 * Funzione : DecidiBluff
 * Il computer decide di fare il bluff in modo casuale in base ad una
 * probabilit….
 * Prima calcoliamo la probalit… in percentuale in cui il computer fa il
 * bluff, la probalit… Š inversamente proporzionata alla quantit… di denaro
 * del computer, meno soldi ha il computer e maggiore Š la probalit… con cui
 * il computer decide di fare il bluff.
 * Se il computer ha una quantit… di soldi maggiore della posta (cioŠ dei
 * soldi con cui parte inizialmente) questa percentuale varia tra il 5%
 * e il 10%, mentre se il computer ha meno soldi della posta iniziale allora
 * questa probalit… varia tra il 10% e il 40%.
 * Una volta calcolata la probabilit… viene calcolato un numero casuale,
 * questo numero casuale viene diviso per 100 / perc, se il resto di questa
 * divisione Š uguale a 0 viene restituito TRUE, altrimenti FALSE.
 * Se la variabile globale bluff ha gi… valore TRUE, la funzione restituisce
 * immediatamente TRUE senza verificare se il computer decide di bluffare,
 * poichŠ questo significa che in una chiamata precedente aveva gi… deciso
 * di bluffare.
 * Anche se il computer ha un punteggio maggiore del Tris la funzione non
 * verifica se bluffare o meno (poichŠ non Š ha bisogno).
 */

bool DecidiBluff(void)
{
     int perc;    /* probabilit… in percentuale di fare il bluff */
     Punteggio x = SommaPunti(cpu);

     /* restituisce subito TRUE poichŠ il computer gi… sta bluffando */
     if(bluff) return(TRUE);

     if((x.punto <= P_TRIS) && (soldi_cpu > 0)) {
	if(soldi_cpu >= posta)
	   /* la percentuale varia tra il 5% e il 10% */
	   perc = ((posta - (soldi_cpu - posta)) * 5 / (double) posta + 0.5) + 5;
	else
	   /* la percentuale varia tra il 10% e il 40% */
	   perc = ((posta - soldi_cpu) * 40 / (double) posta + 0.5) + 10;
	randomize();
	/* se il resto della divisione Š 0 restituisce TRUE altrimenti FALSE */
	return(!(rand() % (100 / perc)));
     }
     else return(FALSE);
}