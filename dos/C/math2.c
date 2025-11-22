#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define U 30
#define X_INF -5
#define X_SUP 17.5
#define F sin(x)

/*
double Sin(double x) { return sin(-x); }
double Cos(double x) { return cos(x); }
double Tan(double x) { return tan(-x); }
double Asin(double x) { return asin(-x); }
double Acos(double x) { return -acos(x); }
double Atan(double x) { return atan(-x); }
double Abs(double x) { return -fabs(x); }
double Sqrt(double x) { return -sqrt(x); }
*/

void AsseOrizzontale(double y);
void AsseVerticale(double x);
void DisegnaAssi(int x, int y);
void TracciaFunzione(void);
void TracciaPuntiPiGrego(int n);
void TracciaPuntiPiGregoX(int n);

void main(void)
{
  int gdriver = DETECT, gmode, errorcode;
  double x;

  initgraph(&gdriver, &gmode, "graphic");
  errorcode = graphresult();
  if (errorcode != grOk) {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    exit(1);
  }
  settextjustify(1, 1);

  DisegnaAssi(580, 350);
  TracciaPuntiPiGrego(5);
//  TracciaPuntiPiGregoX(5);
//  AsseOrizzontale(-1);
  TracciaFunzione();

  getch();
  closegraph();
}

void AsseOrizzontale(double x)
{
    setcolor(5);
    setlinestyle(DASHED_LINE, 1, 1);
    line(0, 240-U*x, 639, 240-U*x);
}

void AsseVerticale(double x)
{
    setcolor(3);
    setlinestyle(DOTTED_LINE, 1, 1);
    line(320+U*x, 0, 320+U*x, 479);
}

void DisegnaAssi(int x, int y)
{
    char *names_pi[] = {"-2P","-3/2P","-P","-P/2","0","P/2","P","3/2P","2P" };
    char buffer[10];
    int i, k;

    setpalette(12, BLACK);
    setbkcolor(15);
    setcolor(4);
    /* asse x */
    line(0, 240, x, 240);
    line(x, 240, x - 10, 230);
    line(x, 240, x - 10, 250);

    /* asse y */
    line(40, 479 - y, 40, 479);
    line(40, 479 - y, 30, 489 - y);
    line(40, 479 - y, 50, 489 - y);

    /*
    setcolor(1);
    for(i=X_INF; i<=X_SUP; i++) {
       sprintf(buffer, "%d", i);
       outtextxy(320+U*i, 250, buffer);
       if(i != 0) {
	 setlinestyle(DOTTED_LINE, 1, 1);
	 line(320+U*i, 0, 320+U*i, 479);
       }
    }
    settextjustify(1, 2);
    settextstyle(0, 1, 0);
    setcolor(2);
    for(k=-4; k<=4; k++) {
      if(k != 0) {
	outtextxy(320+U*(M_PI/2)*k, 250, names_pi[k + 4]);
	setlinestyle(DASHED_LINE, 1, 1);
	line(320+U*(M_PI/2)*k, 0, 320+U*(M_PI/2)*k, 479);
      }
    }
    */
}


void TracciaFunzione(void)
{
    double x;
    for(x=X_INF; x<=X_SUP; x=x+0.001) {
      putpixel(40 + U * x, 240 - (U * (F)), 12);
    }
/*
    for(x=M_PI+0.01; x<3*M_PI/2; x=x+0.01) {
      putpixel(320+U*x, 240+ (U * (F)), getmaxcolor());
    }
    for(x=3*M_PI/2 + 0.01; x<2*M_PI; x=x+0.01) {
      putpixel(320+U*x, 240+ (U * (F)), getmaxcolor());
    }
 */
}

void TracciaPuntiPiGrego(int n)
{
    int i;
    char pi = 'P';
    char buffer[10];

    if(n > 0) {
	setcolor(12);
	for(i=1; i<=n; i++)
	    line(40+U*M_PI*i, 230, 40+U*M_PI*i, 250);
    }
}

void TracciaPuntiPiGregoX(int n)
{
    int i;
    char pi = 'P';
    char buffer[10];

    if(n > 0) {
	setcolor(12);
	for(i=1; i<=n; i++) {
	    line(40+U*M_PI*i-5, 235, 40+U*M_PI*i+5, 245);
	    line(40+U*M_PI*i+5, 235, 40+U*M_PI*i-5, 245);
	}
    }
}