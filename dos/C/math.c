#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define U 40
#define X_INF -10
#define X_SUP 10
#define F 1/fabs(1/(atan(x)-M_PI/4))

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
void DisegnaAssi(void);
void TracciaFunzione(void);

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

  DisegnaAssi();
  AsseOrizzontale(1);
  AsseOrizzontale(-1);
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

void DisegnaAssi(void)
{
    char *names_pi[] = {"-2P","-3/2P","-P","-P/2","0","P/2","P","3/2P","2P" };
    char buffer[10];
    int i, k;

    settextjustify(1, 1);
    setcolor(4);
    line(0, 240, 639, 240);
    line(320, 0, 320, 479);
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
}


void TracciaFunzione(void)
{
    double x;
    for(x=X_INF; x<=X_SUP; x=x+0.01) {
      putpixel(320+U*x, 240- (U * (F)), getmaxcolor());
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