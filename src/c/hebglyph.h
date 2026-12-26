#pragma once
// Police hebraique dessinee (sans fichier de police) : un bitmap par lettre.
// Aplite : une ligne de glyphe tient sur 8 bits (la seule lettre de 9 pixels, le chin, garde son 9e pixel
// dans HEBF14_HI) : economise environ 670 octets de RAM.
#ifdef PBL_PLATFORM_APLITE
typedef unsigned char HebRow;
#else
typedef unsigned short HebRow;
#endif
typedef struct {
  unsigned char h, base, n;           // hauteur, lignes au-dessus de la ligne de base, nombre de glyphes
  const unsigned short *cp;           // points de code Unicode (tries)
  const unsigned char *w;             // largeur de chaque glyphe
  const HebRow *rows;         // n * h lignes ; bit de poids fort = pixel de gauche
} HebFont;
extern const HebFont HEBF14, HEBF16;
extern const unsigned char HEBF14_HI[14];   // 9e pixel des glyphes de 9 pixels (taille 14)
