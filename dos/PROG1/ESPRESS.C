/* 3.4 La valutazione delle espressioni */

#include <stdio.h>

#define MAX_STACK_SIZE 100  /* dimensione massima dello stack */
#define MAX_ESPR_SIZE 100   /* dimensione massima dell'espressione */

typedef enum { parensx, parendx, plus, meno, per, dividi,
	       mod, eos, operando } precedenza;
int stack[MAX_STACK_SIZE];  /* stack globale */
char espr[MAX_ESPR_SIZE];  /* stringa di input */

static int prd[] = { 0, 19, 12, 12, 13, 13, 13, 0 };
static int prf[] = { 20, 19, 12, 12, 13, 13, 13, 0 };

int valuta(void);
precedenza get_token(char *simbolo, int *n);
void postfix(void);

void add(int *top, int dato);
int delet(int *top);

/* ESERCIZIO n.2 */
void print_token(precedenza simbolo);

void main()
{
   /* prova funzioni */
   printf("\nInserisci un'espressione infissa:");
   gets(espr);
   printf("L'equivalente postfisso Š:");
   postfix();
   printf("\nInserisci un'espressione postfissa:");
   gets(espr);
   printf("Il valore dell'espressione Š : %d", valuta());
}

int valuta(void)
{
/* valuta un'espressione postfissa, espr, mantenuta entro una
   variabile globale. '\0' Š la fine dell'espressione. Lo
   stack e top (che indica la cima dello stack) sono
   variabili globali. La funzione get_token serve a fornire
   il tipo di token e il simbolo del carattere. Si suppone
   che gli operandi siano numeri ad una sola cifra. */
   precedenza token;
   char simbolo;
   int op1, op2;
   int n = 0;     /* contatore per la stringa dell'espressione */
   int top = -1;
   token = get_token(&simbolo, &n);
   while(token != eos) {
       if(token == operando)
	   add(&top, simbolo - '0');  /* inserisce nello stack */
       else {
	   op2 = delet(&top);
	   op1 = delet(&top);
	   switch(token) {
	       case plus:   add(&top, op1+op2);
			    break;
	       case meno:   add(&top, op1-op2);
			    break;
	       case per:    add(&top, op1*op2);
			    break;
	       case dividi: add(&top, op1/op2);
			    break;
	       case mod:    add(&top, op1%op2);
	   }
       }
       token = get_token(&simbolo, &n);
   }
   return delet(&top); /* restituisce il risultato */
}

precedenza get_token(char *simbolo, int *n)
{
/* acquisisce il token successivi; simbolo Š
   la rappresentazione del carattere che viene fornito;
   il token Š rappresentato dal suo valore enumerativo,
   che Š fornito nel nome della funzione */
   *simbolo = espr[(*n)++];
   switch(*simbolo) {
       case '(' : return parensx;
       case ')' : return parendx;
       case '+' : return plus;
       case '-' : return meno;
       case '/' : return dividi;
       case '*' : return per;
       case '%' : return mod;
       case '\0': return eos;
       default  : return operando; /* nessuna verifica
		     errori; operando Š il caso standard */
   }
}

void postfix(void)
{
/* trasforma un espressione infissa nell'equivalente
   postfissa.
   La stringa dell'espressione, lo stack e top
   sono variabili globali */
   char simbolo;
   precedenza token;
   int n = 0;
   int top = 0;  /* pone eos nella stringa */
   stack[0] = eos;
   for(token = get_token(&simbolo, &n); token != eos;
			  token = get_token(&simbolo, &n)) {
       if(token == operando)
	   printf("%c", simbolo);
       else if(token == parendx) {
	   /* svuota lo stack fino alla parentesi sinistra */
	   while(stack[top] != parensx)
	      print_token(delet(&top));
	   delet(&top);  /* elimina la parentesi sinistra */
       }
       else {
	   /* elimina e visualizza i simboli la cui prd Š
	      maggiore o uguale alla prf del token corrente */
	      while(prd[stack[top]] >= prf[token])
		  print_token(delet(&top));
	      add(&top, token);
       }
   }
   while( (token=delet(&top)) != eos)
      print_token(token);
   printf("\n");
}

void add(int *top, int dato)
{
/* aggiunge un elemento nello stack */
   if(*top > MAX_STACK_SIZE-1) {
	 printf("\nStack pieno !\n");
	 return;
   }
   stack[++(*top)] = dato;
}
int delet(int *top)
{
/* elimina un elemento dallo stack, se lo stack Š vuoto restituisce NULL */
   if(*top == -1) return(NULL);
   return(stack[(*top)--]);
}

/* ESERCIZIO n.2 */
void print_token(precedenza simbolo)
{
/* stampa il simbolo della precedenza */
   switch(simbolo) {
       case parensx : printf("(");
		      break;
       case parendx : printf(")");
		      break;
       case plus    : printf("+");
		      break;
       case meno    : printf("-");
		      break;
       case dividi  : printf("/");
		      break;
       case per     : printf("*");
		      break;
       case mod     : printf("%");
   }

}

