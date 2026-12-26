#pragma once
#include <stdbool.h>
#include <stddef.h>
// Parasha du Chabbat sat_rd, ou nom de la fete (renvoie alors true).
bool parasha_text(int sat_rd, bool il, bool he, char *out, size_t n);
// Textes de la semaine : cellule de l'heure, paracha d'un Chabbat de fete, ligne du bas.
bool parasha_week(int sat_rd, bool il, bool he, char *main_out, char *chag_para,
                  char *bottom, size_t n);
