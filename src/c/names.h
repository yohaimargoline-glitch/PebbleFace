#pragma once
#include <stddef.h>

// Noms lus a la demande dans la ressource NAMES (names.bin), au lieu d'etre en RAM avec le programme.
// Ordre des entrees : 0-53 paracha hebreu, 54-107 paracha anglais,
// 108-134 fetes anglais (index = HolidayId), 135-161 fetes hebreu.
enum {
  NM_PHE = 0,
  NM_PEN = 54,
  NM_HOL_EN = 108,
  NM_HOL_HE = 135,
  NM_COUNT = 162
};

#define NM_LEN 48   // taille de tampon : le plus long nom tient largement

// Copie l'entree idx dans buf (tronquee a n-1 octets). Renvoie la longueur copiee (0 si erreur).
size_t nm_get(int idx, char *buf, size_t n);
