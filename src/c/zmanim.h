#pragma once
// Options d'opinion des horaires (toutes a 0 = Rav Ovadia Yossef), utilisees par zl.c.
// Le calcul des horaires est dans zl.c (entiers) ; ce fichier ne contient plus l'ancien calcul flottant.

typedef struct {
  unsigned char alot;     // 0: 72 min zmaniyot, 1: 72 fixes, 2: 90 fixes, 3: 90 zmaniyot, 4: 16,1 deg
  unsigned char tzeit;    // 0: 13,5 zmaniyot (Ovadia), 1: 8,5 deg, 2: 18 fixes, 3: 24, 4: 40, 5: 72 fixes, 6: 72 zmaniyot
  unsigned char base;     // heures de Chema/Tefila : 0 = Gra (lever-coucher), 1 = Maguen Avraham (alot-tzeit)
  unsigned char lehumra;  // 1 = Mincha Gedola lehumra (au moins 30 min fixes apres Chatzot)
} ZmOpts;

double moon_phase(double jd);   // 0..1 (0 = nouvelle lune), defini dans main.c
