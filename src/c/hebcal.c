#include "hebcal.h"
#include <math.h>

#define HEB_EPOCH (-1373427)

int greg_to_rd(int y, int m, int d) {
  int py = y - 1;
  int rd = 365 * py + py / 4 - py / 100 + py / 400;
  rd += (367 * m - 362) / 12;
  if (m > 2) {
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    rd += leap ? -1 : -2;
  }
  return rd + d;
}

void rd_to_greg(int rd, int *y, int *m, int *d) {
  int z = rd - 719163 + 719468;           // jours depuis 0000-03-01
  int era = (z >= 0 ? z : z - 146096) / 146097;
  int doe = z - era * 146097;
  int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  int mp = (5 * doy + 2) / 153;
  int mm = mp < 10 ? mp + 3 : mp - 9;
  *d = doy - (153 * mp + 2) / 5 + 1;
  *m = mm;
  *y = yoe + era * 400 + (mm <= 2);
}

int rd_weekday(int rd) {
  int w = rd % 7;
  return w < 0 ? w + 7 : w;
}

bool heb_is_leap(int year) { return ((7 * year + 1) % 19) < 7; }

static int elapsed_days(int year) {
  int months = (235 * year - 234) / 19;
  int parts = 12084 + 13753 * months;
  int day = 29 * months + parts / 25920;
  if (((3 * (day + 1)) % 7) < 3) day++;
  return day;
}

static int year_correction(int year) {
  int ny0 = elapsed_days(year - 1);
  int ny1 = elapsed_days(year);
  int ny2 = elapsed_days(year + 1);
  if (ny2 - ny1 == 356) return 2;
  if (ny1 - ny0 == 382) return 1;
  return 0;
}

static int new_year(int year) {
  return HEB_EPOCH + elapsed_days(year) + year_correction(year);
}

int heb_days_in_month(int year, int month) {
  static int cached_year = 0, cached_len = 0;
  if (cached_year != year) {
    cached_year = year;
    cached_len = new_year(year + 1) - new_year(year);
  }
  switch (month) {
    case 2: case 4: case 6: case 10: case 13: return 29;
    case 12: return heb_is_leap(year) ? 30 : 29;
    case 8: return (cached_len % 10 == 5) ? 30 : 29;   // Heshvan long
    case 9: return (cached_len % 10 == 3) ? 29 : 30;   // Kislev court
    default: return 30;
  }
}

static int heb_fixed(int year, int month, int day) {
  int last = heb_is_leap(year) ? 13 : 12;
  int s = new_year(year) + day - 1;
  if (month < 7) {
    for (int m = 7; m <= last; m++) s += heb_days_in_month(year, m);
    for (int m = 1; m < month; m++) s += heb_days_in_month(year, m);
  } else {
    for (int m = 7; m < month; m++) s += heb_days_in_month(year, m);
  }
  return s;
}

HDate heb_from_rd(int rd) {
  int approx = (rd - HEB_EPOCH) * 4 / 1461;   // entier : evite la division en double (sous-estime de 0 ou 1, la boucle corrige)
  int y = approx - 1;
  while (new_year(y + 1) <= rd) y++;
  int m = (rd < heb_fixed(y, 1, 1)) ? 7 : 1;
  while (rd > heb_fixed(y, m, heb_days_in_month(y, m))) m++;
  HDate h = { y, m, rd - heb_fixed(y, m, 1) + 1 };
  return h;
}

const char *heb_month_name(int year, int month) {
  static const char *const names[] = {
    "", "Nisan", "Iyar", "Sivan", "Tamuz", "Av", "Elul",
    "Tishri", "Heshvan", "Kislev", "Tevet", "Shevat", "Adar", "Adar II"
  };
  if (month == 12 && heb_is_leap(year)) return "Adar I";
  if (month < 1 || month > 13) return "";
  return names[month];
}

bool heb_is_yomtov(int rd, bool il) {
  HDate h = heb_from_rd(rd);
  int m = h.month, d = h.day;
  switch (m) {
    case 7:
      return d == 1 || d == 2 || d == 10 || d == 15 || d == 22 ||
             (!il && (d == 16 || d == 23));
    case 1:
      return d == 15 || d == 21 || (!il && (d == 16 || d == 22));
    case 3:
      return d == 6 || (!il && d == 7);
    default:
      return false;
  }
}

static int next_month(int year, int m) {
  bool leap = heb_is_leap(year);
  if (m == 6) return 7;
  if (m == 12) return leap ? 13 : 1;
  if (m == 13) return 1;
  return m + 1;
}

HolidayId heb_holiday(int rd, bool il, int *num) {
  HDate h = heb_from_rd(rd);
  int wd = rd_weekday(rd);
  int m = h.month, d = h.day;
  int adar = heb_is_leap(h.year) ? 13 : 12;
  HolidayId id = H_NONE;
  *num = 0;

  switch (m) {
    case 7:
      if (d == 1 || d == 2) id = H_ROSH_HASHANA;
      else if ((d == 3 && wd != 6) || (d == 4 && wd == 0)) id = H_TZOM_GEDALIA;
      else if (d == 10) id = H_YOM_KIPPUR;
      else if (d == 15) id = H_SUKKOT;
      else if (d == 16) id = il ? H_CHOL_HAMOED : H_SUKKOT_II;
      else if (d >= 17 && d <= 20) id = H_CHOL_HAMOED;
      else if (d == 21) id = H_HOSHANA_RABA;
      else if (d == 22) id = H_SHEMINI_ATZERET;
      else if (d == 23 && !il) id = H_SIMCHAT_TORAH;
      break;
    case 9:
      if (d >= 25) { id = H_CHANUKAH; *num = d - 24; }
      break;
    case 10: {
      int n_ch = (heb_days_in_month(h.year, 9) - 24) + d;
      if (n_ch <= 8) { id = H_CHANUKAH; *num = n_ch; }
      else if (d == 10) id = H_ASARA_BETEVET;
      break;
    }
    case 11:
      if (d == 15) id = H_TU_BISHVAT;
      break;
    case 1:
      if (d == 15) id = H_PESACH;
      else if (d == 16) id = il ? H_CHOL_HAMOED : H_PESACH_II;
      else if (d >= 17 && d <= 20) id = H_CHOL_HAMOED;
      else if (d == 21) id = H_PESACH_VII;
      else if (d == 22 && !il) id = H_PESACH_VIII;
      break;
    case 2:
      if (d == 18) id = H_LAG_BAOMER;
      break;
    case 3:
      if (d == 6) id = H_SHAVUOT;
      else if (d == 7 && !il) id = H_SHAVUOT_II;
      break;
    case 4:
      if ((d == 17 && wd != 6) || (d == 18 && wd == 0)) id = H_TZOM_TAMUZ;
      break;
    case 5:
      if ((d == 9 && wd != 6) || (d == 10 && wd == 0)) id = H_TISHA_BEAV;
      break;
    default:
      break;
  }

  if (id == H_NONE && m == adar) {
    if (d == 14) id = H_PURIM;
    else if (d == 15) id = H_SHUSHAN_PURIM;
    else if ((d == 13 && wd != 6) || (d == 11 && wd == 4)) id = H_TAANIT_ESTHER;
  }

  if (id == H_NONE) {
    if (d == 1 && m != 7) { id = H_ROSH_CHODESH; *num = m; }
    else if (d == 30) { id = H_ROSH_CHODESH; *num = next_month(h.year, m); }
  }

  if (id == H_NONE) {
    int omer = 0;
    if (m == 1 && d >= 16) omer = d - 15;
    else if (m == 2) omer = 15 + d;
    else if (m == 3 && d <= 5) omer = 44 + d;
    if (omer > 0) { id = H_OMER; *num = omer; }
  }
  return id;
}

int heb_to_rd(int year, int month, int day) { return heb_fixed(year, month, day); }
int heb_next_month(int year, int m) { return next_month(year, m); }

Molad heb_molad(int y, int m) {
  unsigned tm = (235u * (unsigned)y - 234u) / 19u;          // mois ecoules avant l'annee y
  tm += (m >= 7) ? (unsigned)(m - 7) : (unsigned)((heb_is_leap(y) ? 13 : 12) - 6 + (m - 1));
  // molad = BaHaRaD + tm lunaisons, en heure civile (BaHaRaD est compte depuis 18h), modulo une semaine
  unsigned wc = (25920u + 5u * 1080u + 204u - 6u * 1080u + (tm * 39673u) % 181440u) % 181440u;
  Molad r;
  r.day = (int)(wc / 25920u);
  unsigned rem = wc % 25920u;
  r.hour = (int)(rem / 1080u);
  unsigned rh = rem % 1080u;
  r.min = (int)(rh / 18u);
  r.parts = (int)(rh % 18u);
  return r;
}
