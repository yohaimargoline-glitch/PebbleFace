#pragma once
// Textes hebreux/anglais. Les chaines hebraiques sont ecrites en ordre LOGIQUE
// (lecture de droite a gauche) puis converties en ordre VISUEL pour Pebble,
// qui dessine toujours de gauche a droite.

#include <stddef.h>
#include <stdbool.h>
#include "hebcal.h"

// Convertit une chaine UTF-8 logique en ordre visuel (les nombres restent lisibles).
void heb_visual(const char *logical_utf8, char *out, size_t n);

// Nombre en lettres hebraiques (14 -> י״ד), en UTF-8 logique.
void heb_gematria(int n, char *out, size_t sz);

// "14 Kislev 5787" ou "י״ד כסלו ה׳תשפ״ז" (logique si heb, sinon anglais).
void heb_date_string(HDate d, bool he, char *out, size_t sz);

const char *heb_month_text(int year, int month, bool he);
char *put_int(char *o, int v);
char *put_str(char *o, const char *s);
void heb_holiday_text(HolidayId id, int num, int year, bool he, char *out, size_t sz);

// Noms des horaires : index = IDs ci-dessous.
enum { Z_ALOT, Z_NETZ, Z_SHMA_MGA, Z_SHMA_GRA, Z_CHATZOT, Z_MINCHA, Z_PLAG,
       Z_CANDLES, Z_SHKIA, Z_TZEIT, Z_HAVDALAH, Z_TEFILA, Z_COUNT };
const char *zman_text(int id, bool he);
