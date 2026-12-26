#include "hebtext.h"
#include <string.h>
#include "names.h"

// Noms des fetes : lus dans la ressource NAMES (names.h), pas en RAM.
// ---------- Fetes ----------
void heb_holiday_text(HolidayId id, int num, int year, bool he, char *out, size_t sz) {
  char base[NM_LEN];
  nm_get((he ? NM_HOL_HE : NM_HOL_EN) + (int)id, base, sizeof base);
  char t[56], *o = put_str(t, base);                 // sans snprintf : plus petit, et borne par sz plus bas
  switch (id) {
    case H_CHANUKAH:
      if (num > 0) {
        *o++ = ' ';
        if (he) { char g[8]; heb_gematria(num, g, sizeof g); put_str(o, g); }
        else put_int(o, num);
      }
      break;
    case H_ROSH_CHODESH:
      *o++ = ' ';
      put_str(o, heb_month_text(year, num, he));
      break;
    case H_OMER:
      *o++ = ' ';
      put_int(o, num);
      break;
    default:
      break;
  }
  if (sz == 0) return;
  size_t n = strlen(t);
  if (n >= sz) n = sz - 1;
  memcpy(out, t, n);
  out[n] = 0;
}
