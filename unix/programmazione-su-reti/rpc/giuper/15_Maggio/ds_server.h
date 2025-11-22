//strutture dati interne del server

//lista delle prenotazioni
typedef struct _Prenotazione {
	char nome[15];
	char cognome[15];
	char matricola[15];
	struct _Prenotazione *next;
} Prenotazione;


//lista delle date
typedef struct _DataAttiva {
	char data[15];
	int disponibilita;
	struct _DataAttiva *next;
	Prenotazione *prenotazione; //punta alla lista
				    //delle prenotazioni per la data
} DataAttiva;
