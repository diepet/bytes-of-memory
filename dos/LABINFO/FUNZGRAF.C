/* File : funzgraf.c
 * Il programma contiene alcune funzioni grafiche create utilizzando la
 * libreria grafica di Roberts
 */

# include <stdio.h>
# include "graphics.h"

void Circle(double r, double x, double y);
void Rectangle(double x, double y);
void MovePenFromCursor(double x, double y);
void DrawLineAssolute(double x, double y);

int main(void)
{                                                                                                                                                        
    InitGraphics();
    printf("Esempio di funzione Circle(r, x, y)");
    Circle(1.0, 1.0, 1.0);
    getchar();
    printf("Esempio di funzione Rectangle(x, y)");
    Rectangle(2.0, 2.0);
    getchar();
    printf("Esempio di funzione DrawLineAssolute(x, y)");
    DrawLineAssolute(1.0, 0.0);
}

/* Funzione : Circle(double r, double x, double y)
 * Uso : Circle(r. x. y);
 * Traccia un cerchio con il centro di coordinate x, y e di raggio r
 */
void Circle(double r, double x, double y)
{
    MovePen(x+r, y);
    DrawArc(r, 0, 360);
}

/* Funzione : Rectangle(double x, double y)
 * Uso : Rectangle(x, y);
 * Traccia un rettangolo
 */
void Rectangle(double x, double y)
{
    DrawLine(x, 0);
    DrawLine(0, y);
    DrawLine(-x, 0);
    DrawLine(0, -y);
}

/* Funzione : MovePenFromCursor(double x, double y)
 * Uso : MovePenFromCursor(x, y);
 * Sposta il cursore di posizioni x e y rispetto alla posizione corrente
 * del cursore
 */
void MovePenFromCursor(double x, double y)
{
    MovePen(GetCurrentX()+x, GetCurrentY()+y);
}

/* Funzione : DrawLineAssolute(double x, double y)
 * Uso : DrawLineAssolute(x, y);
 * Traccia una linea dalla posizione corrente del cursore alla posizione
 * x, y
 */
void DrawLineAssolute(double x, double y)
{
    DrawLine(x-GetCurrentX(), y-GetCurrentY());
}