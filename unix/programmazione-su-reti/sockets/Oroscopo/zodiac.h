#ifndef __zodiac_h
#define __zodiac_h

#define ZODIAC_PORT 3002

typedef enum {
    ARIETE,
    TORO,
    GEMELLI,
    CANCRO,
    LEONE,
    VERGINE,
    BILANCIA,
    SCORPIONE,
    SAGITTARIO,
    CAPRICORNO,
    ACQUARIO,
    PESCI
} t_segno;

#define FILE_ARIETE "Ariete"
#define FILE_TORO "Toro"
#define FILE_GEMELLI "Gemelli"
#define FILE_CANCRO "Cancro"
#define FILE_LEONE "Leone"
#define FILE_VERGINE "Vergine"
#define FILE_BILANCIA "Bilancia"
#define FILE_SCORPIONE "Scorpione"
#define FILE_SAGITTARIO "Sagittario"
#define FILE_CAPRICORNO "Capricorno"
#define FILE_ACQUARIO "Acquario"
#define FILE_PESCI "Pesci"

static const char *files_zodiac[] = {
    FILE_ARIETE,
    FILE_TORO,
    FILE_GEMELLI,
    FILE_CANCRO,
    FILE_LEONE,
    FILE_VERGINE,
    FILE_BILANCIA,
    FILE_SCORPIONE,
    FILE_SAGITTARIO,
    FILE_CAPRICORNO,
    FILE_ACQUARIO,
    FILE_PESCI
};

#define QUIT_OROSCOPO "$$QUIT$$\n"

t_segno NumeroSegno(char *segno);
const char *FileSegno(char *segno);

#endif




