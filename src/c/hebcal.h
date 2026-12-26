#pragma once
// Calendrier hebraique 100 % hors-ligne (algorithme arithmetique de
// "Calendrical Calculations"), jours feries, jeunes, Omer, Roch 'Hodech.

#include <stdbool.h>
#include <stddef.h>

typedef struct {
  int year;   // annee hebraique (ex. 5787)
  int month;  // Nisan = 1 ... Elloul = 6, Tichri = 7 ... Adar = 12, Adar II = 13
  int day;
} HDate;

// "Rata Die" : jour 1 = 1er janvier de l'an 1 (calendrier gregorien).
int greg_to_rd(int year, int month, int day);
// 0 = dimanche ... 6 = samedi (Shabbat)
int rd_weekday(int rd);

// Inverse de greg_to_rd.
void rd_to_greg(int rd, int *year, int *month, int *day);

bool heb_is_leap(int year);

// Molad : jour (0 = dimanche), heure civile traditionnelle, minutes, chalakim.
typedef struct { int day, hour, min, parts; } Molad;
Molad heb_molad(int year, int month);
int heb_to_rd(int year, int month, int day);
int heb_next_month(int year, int month);   // si month == 6 (Elloul), l'annee suivante commence
int heb_days_in_month(int year, int month);
HDate heb_from_rd(int rd);
const char *heb_month_name(int year, int month);

// Jour chome (Yom Tov) : Roch Hachana, Kippour, Souccot, Pessah, Chavouot...
bool heb_is_yomtov(int rd, bool israel);

typedef enum {
  H_NONE = 0,
  H_ROSH_HASHANA, H_TZOM_GEDALIA, H_YOM_KIPPUR, H_SUKKOT, H_SUKKOT_II, H_CHOL_HAMOED,
  H_HOSHANA_RABA, H_SHEMINI_ATZERET, H_SIMCHAT_TORAH,
  H_CHANUKAH,        // num = n-ieme jour (1..8)
  H_ASARA_BETEVET, H_TU_BISHVAT,
  H_PESACH, H_PESACH_II, H_PESACH_VII, H_PESACH_VIII, H_LAG_BAOMER,
  H_SHAVUOT, H_SHAVUOT_II, H_TZOM_TAMUZ, H_TISHA_BEAV,
  H_PURIM, H_SHUSHAN_PURIM, H_TAANIT_ESTHER,
  H_ROSH_CHODESH,    // num = numero du mois qui commence
  H_OMER             // num = jour de l'Omer (1..49)
} HolidayId;

// Jour special (fete, jeune, Roch 'Hodech, Omer...). H_NONE si aucun.
HolidayId heb_holiday(int rd, bool israel, int *num);
