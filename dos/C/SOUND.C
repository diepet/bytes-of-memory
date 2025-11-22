/* File : SOUND.C
 *
 */

#include<dos.h>
#include<stdio.h>

#define MIN 1000
#define A 262
#define D 262
#define DD 277
#define R 294
#define RD 311
#define M 330
#define F 349
#define FD 370
#define SO 392
#define SOD 415
#define L 440
#define LD 466
#define SI 494

void MUSICA(void);
void MDO(int);
void DOD(int);
void RE(int);
void RED(int);
void MI(int);
void FA(int);
void FAD(int);
void SOL(int);
void SOLD(int);
void LA(int);
void LAD(int);
void MSI(int);
void SB(int);
void MINI(void);
void SM(void);
void C(void);
void SC(void);
void B(void);
void SBI(void);
void PAUSA(void);
int appr(double);

main()
{
 MUSICA();
 return 0;
}

void MDO(int K)
{
	 sound(K*D);
}

void DOD(int K)
{
	 sound(K*DD);
}

void RE(int K)
{
	 sound(K*R);
}

void RED(int K)
{
	 sound(K*RD);
}

void MI(int K)
{
	 sound(K*M);
}

void FA(int K)
{
	 sound(K*F);
}

void FAD(int K)
{
	 sound(K*FD);
}

void SOL(int K)
{
	 sound(K*SO);
}

void SOLD(int K)
{
	 sound(K*SOD);
}

void LA(int K)
{
	 sound(K*L);
}

void LAD(int K)
{
	 sound(K*LD);
}

void MSI(int K)
{
	 sound(K*SI);
}

void SB()
{
	  delay(2*MIN);
	  nosound();
}

void MINI()
{
	  delay(MIN);
	  nosound();
}

void SM()
{
	  delay(appr(MIN/2));
	  nosound();
}

void C()
{
	  delay(appr(MIN/4));
	  nosound();
}

void SC()
{
	  delay(appr(MIN/8));
	  nosound();
}
void B()
{
	  delay(appr(MIN/16));
	  nosound();
}

void SBI()
{
	  delay(appr(MIN/32));
	  nosound();
}

void PAUSA()
{
	  nosound();
}

int appr(double x)
{
   return(x + 0.5);
}

void MUSICA()
{
     C();DOD(2);SM(); RE(2);SM();DOD(2);C();RE(2);C(); DOD(2);C();MSI(1);C();
     DOD(2); SM(); RE(2); SM(); DOD(2); C(); RE(2); C(); DOD(2); C();
     LA(1); C(); PAUSA();
     LA(1); C(); MSI(1); C(); MSI(1); C();
     SOL(1); C(); MSI(1); C(); RE(2); C(); RE(2); C(); DOD(2); SM();
     PAUSA(); C();
     DOD(2); C(); DOD(2); C(); DOD(2); C(); C(); DOD(2); SM();
     RE(2); SM(); DOD(2); C(); RE(2); C();
     DOD(2); C(); MSI(1); C(); DOD(2); SM(); RE(2); SM();
     DOD(2); C(); RE(2); C(); DOD(2); C();
     LA(1); C(); PAUSA(); LA(1); C();
     MSI(1); C(); MSI(1); C(); SOL(1); C(); MSI(1); C(); RE(2); SM();
     MI(2); SM();
}