#pragma once
// Calcul des zmanim en ENTIERS (virgule fixe), pour Aplite : pas de routine double ni flottante.
// Toutes les valeurs horaires sont en minutes Q16 (minutes x 65536), relatives a minuit local.
#include <stdint.h>
#include <stdbool.h>
#include "zmanim.h"   /* ZmOpts */

#define ZL_NAN INT32_MIN
#define ZL_VALID(x) ((x) != ZL_NAN)

typedef struct {
  int32_t alot, netz, shma_mga, shma_gra, tefila_gra, misheyakir, tefila_mga, chatzot,
          mincha_gedola, plag, shkia, tzeit, shma_sel, tefila_sel, shaah;
} ZmLite;

// lat, lon : degres x 65536 ; utc_offset : minutes x 65536
void zl_compute(int year, int month, int day, int32_t lat16, int32_t lon16, int32_t off16,
                const ZmOpts *o, ZmLite *z);

// Degres x 10000 (valeur envoyee par le telephone) -> degres x 65536, arrondi.
static inline int32_t zl_deg4(int32_t v) {
  int64_t x = (int64_t)v * 65536;
  return (int32_t)((x + (x >= 0 ? 5000 : -5000)) / 10000);
}
