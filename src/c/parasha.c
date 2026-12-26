#include "parasha.h"
#include <stdio.h>
#include "hebcal.h"
#include "sedra_data.h"
#include "names.h"

// Les noms des paracha sont dans la ressource NAMES (names.h), lus a la demande.

// Remplit out avec la parasha du Chabbat sat_rd, ou le nom de la fete.
bool parasha_text(int sat_rd, bool il, bool he, char *out, size_t n) {
  HDate hd = heb_from_rd(sat_rd);
  int ny = heb_to_rd(hd.year, 7, 1), wd = rd_weekday(ny);
  int key = wd * 1000 + heb_to_rd(hd.year + 1, 7, 1) - ny;
  int week = (sat_rd - ny - (6 - wd + 7) % 7) / 7;
  const Year *t = il ? IL : DIA;
  int count = il ? (int)(sizeof IL / sizeof IL[0]) : (int)(sizeof DIA / sizeof DIA[0]);
  for (int i = 0; i < count; i++) {
    if (t[i].key != key) continue;
    int c = t[i].w[week];
    if (c == 0) break;                      // Chabbat de fete
    int p = (c & 63) - 1;
    char a[NM_LEN], b[NM_LEN];
    nm_get((he ? NM_PHE : NM_PEN) + p, a, sizeof a);
    if (c & 64) {
      nm_get((he ? NM_PHE : NM_PEN) + p + 1, b, sizeof b);
      snprintf(out, n, "%s-%s", (he && p == 28) ? "אחרי" : a, b);
    } else {
      snprintf(out, n, "%s", a);
    }
    return false;
  }
  const char *name;
  if (hd.month == 1) name = he ? "פסח" : "Pesach";
  else if (hd.month == 3) name = he ? "שבועות" : "Shavuot";
  else if (hd.day <= 2) name = he ? "ראש השנה" : "Rosh Hashana";
  else if (hd.day == 10) name = he ? "יום כיפור" : "Yom Kippur";
  else if (hd.day >= 22) name = he ? "שמיני עצרת" : "Shemini Atzeret";
  else name = he ? "סוכות" : "Sukkot";
  snprintf(out, n, "%s", name);
  return true;
}

// Chabbat de fete : paracha lue a Minha (Vezot HaBerakha a Souccot).
// sat_rd : le Chabbat de la semaine. bottom recoit la paracha suivante.
bool parasha_week(int sat_rd, bool il, bool he, char *main_out, char *chag_para,
                  char *bottom, size_t n) {
  bool chag = parasha_text(sat_rd, il, he, main_out, n);
  int s = sat_rd;
  chag_para[0] = 0;
  if (chag) {
    HDate hd = heb_from_rd(sat_rd);
    if (hd.month == 7 && hd.day >= 15) {
      char v[NM_LEN];
      nm_get((he ? NM_PHE : NM_PEN) + 53, v, sizeof v);
      snprintf(chag_para, n, "%s", v);
    } else {
      do { s += 7; } while (parasha_text(s, il, he, chag_para, n));
    }
  }
  do { s += 7; } while (parasha_text(s, il, he, bottom, n));
  return chag;
}
