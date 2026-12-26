#include "hebtext.h"
#include <stdio.h>
#include <string.h>

// ---------- UTF-8 <-> points de code (ASCII + 2 octets suffisent pour l'hebreu) ----------
static int decode(const char *s, unsigned short *cp, int max) {
  int n = 0;
  const unsigned char *p = (const unsigned char *)s;
  while (*p && n < max) {
    if (*p < 0x80) { cp[n++] = *p++; }
    else if ((*p & 0xE0) == 0xC0 && p[1]) { cp[n++] = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F); p += 2; }
    else p++;  // octet inattendu : ignore
  }
  return n;
}

static size_t encode(const unsigned short *cp, int n, char *out, size_t sz) {
  size_t o = 0;
  for (int i = 0; i < n; i++) {
    if (cp[i] < 0x80) { if (o + 1 >= sz) break; out[o++] = (char)cp[i]; }
    else { if (o + 2 >= sz) break; out[o++] = (char)(0xC0 | (cp[i] >> 6)); out[o++] = (char)(0x80 | (cp[i] & 0x3F)); }
  }
  out[o] = 0;
  return o;
}

static bool digitish(unsigned short c) {
  return (c >= '0' && c <= '9') || c == '/' || c == ':' || c == '.';
}

void heb_visual(const char *logical, char *out, size_t n) {
  static unsigned short in[40], vis[40];
  int len = decode(logical, in, 40), o = 0;
  int i = len - 1;
  while (i >= 0) {
    if (digitish(in[i])) {                 // un nombre garde son sens de lecture
      int j = i;
      while (j > 0 && digitish(in[j - 1])) j--;
      for (int k = j; k <= i; k++) vis[o++] = in[k];
      i = j - 1;
    } else {
      vis[o++] = in[i--];
    }
  }
  encode(vis, o, out, n);
}

// ---------- Gematria ----------
void heb_gematria(int n, char *out, size_t sz) {
  static const unsigned short UNITS[10] = {0, 0x5D0, 0x5D1, 0x5D2, 0x5D3, 0x5D4, 0x5D5, 0x5D6, 0x5D7, 0x5D8};
  static const unsigned short TENS[10]  = {0, 0x5D9, 0x5DB, 0x5DC, 0x5DE, 0x5E0, 0x5E1, 0x5E2, 0x5E4, 0x5E6};
  static const unsigned short HUND[4]   = {0, 0x5E7, 0x5E8, 0x5E9};  // 100 200 300
  static unsigned short l[6];
  int k = 0;
  if (n < 0) n = 0;
  n %= 1000;                                                 // tolere les annees (5787 -> 787)
  while (n >= 400 && k < 2) { l[k++] = 0x5EA; n -= 400; }
  if (n >= 100) { l[k++] = HUND[n / 100]; n %= 100; }
  if (n == 15) { l[k++] = 0x5D8; l[k++] = 0x5D5; }          // ט״ו
  else if (n == 16) { l[k++] = 0x5D8; l[k++] = 0x5D6; }     // ט״ז
  else {
    if (n >= 10) { l[k++] = TENS[n / 10]; n %= 10; }
    if (n > 0) l[k++] = UNITS[n];
  }
  static unsigned short r[8];
  int o = 0;
  if (k == 1) { r[o++] = l[0]; r[o++] = 0x5F3; }            // א׳
  else {
    for (int i = 0; i < k - 1; i++) r[o++] = l[i];
    r[o++] = 0x5F4;                                        // ״
    r[o++] = l[k - 1];
  }
  encode(r, o, out, sz);
}

// ---------- Mois ----------
const char *heb_month_text(int year, int month, bool he) {
  static const char *const HE[] = {
    "", "ניסן", "אייר", "סיוון", "תמוז", "אב", "אלול",
    "תשרי", "חשוון", "כסלו", "טבת", "שבט", "אדר", "אדר ב׳"
  };
  if (!he) return heb_month_name(year, month);
  if (month == 12 && heb_is_leap(year)) return "אדר א׳";
  if (month < 1 || month > 13) return "";
  return HE[month];
}

// Ecrit un entier (sans printf : trop gros pour l'Aplite). Retourne la fin de la chaine.
char *put_int(char *o, int v) {
  char t[12]; int n = 0;
  if (v < 0) { *o++ = '-'; v = -v; }
  do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
  while (n) *o++ = t[--n];
  *o = 0;
  return o;
}
char *put_str(char *o, const char *s) { while (*s) *o++ = *s++; *o = 0; return o; }

void heb_date_string(HDate d, bool he, char *out, size_t sz) {
  (void)sz;
  char *o = out;
  if (!he) {
    o = put_int(o, d.day); o = put_str(o, " ");
    o = put_str(o, heb_month_name(d.year, d.month)); o = put_str(o, " ");
    put_int(o, d.year);
    return;
  }
  char day[16], yr[16];
  heb_gematria(d.day, day, sizeof day);
  heb_gematria(d.year % 1000, yr, sizeof yr);
  o = put_str(o, day); o = put_str(o, " ");
  o = put_str(o, heb_month_text(d.year, d.month, true)); o = put_str(o, " ");
  put_str(o, yr);
}

// ---------- Horaires ----------
const char *zman_text(int id, bool he) {
  static const char *const EN[Z_COUNT] = {
    "Alot", "Netz", "Shma MGA", "Shma GRA", "Chatzot", "Mincha G.", "Plag",
    "Candles", "Shkia", "Tzeit", "Havdalah", "Sof Tefila"
  };
  static const char *const HE[Z_COUNT] = {
    "עלות", "הנץ", "שמע מג״א", "שמע גר״א", "חצות", "מנחה ג׳", "פלג",
    "הדלקה", "שקיעה", "צאת", "הבדלה", "סוף תפילה"
  };
  if (id < 0 || id >= Z_COUNT) return "";
  return he ? HE[id] : EN[id];
}
