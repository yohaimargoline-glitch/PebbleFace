#pragma once
// Fonctions mathematiques minimales, ecrites ici pour ne pas lier la bibliotheque math
// complete (trop grosse pour l'Aplite : 24 Ko de memoire en tout).
// Precision verifiee sur PC : erreur < 1e-9 sur les angles utilises par le calcul des zmanim.

#define L_PI    3.14159265358979323846
#define L_HALFPI 1.57079632679489661923
#define NAN_L   (0.0 / 0.0)

static inline double l_floor(double x) {
  long i = (long)x;                      // tronque vers zero
  return (double)((double)i > x ? i - 1 : i);
}

static inline double l_fmod_pos(double x, double y) {   // y > 0, resultat dans [0, y)
  return x - y * l_floor(x / y);
}

static inline double l_sin(double x) {
  x -= 2.0 * L_PI * l_floor(x / (2.0 * L_PI) + 0.5);     // [-pi, pi]
  if (x > L_HALFPI) x = L_PI - x;
  else if (x < -L_HALFPI) x = -L_PI - x;
  double x2 = x * x;
  return x * (1.0 + x2 * (-1.0 / 6 + x2 * (1.0 / 120 + x2 * (-1.0 / 5040 + x2 * (1.0 / 362880
         + x2 * (-1.0 / 39916800 + x2 * (1.0 / 6227020800.0 + x2 * (-1.0 / 1307674368000.0))))))));
}
static inline double l_cos(double x) { return l_sin(x + L_HALFPI); }

static inline double l_sqrt(double x) {   // x >= 0
  if (x <= 0.0) return 0.0;
  double s = 1.0;
  while (x < 0.25) { x *= 4.0; s *= 0.5; }
  while (x > 4.0) { x *= 0.25; s *= 2.0; }
  double g = (x + 1.0) * 0.5;
  for (int i = 0; i < 6; i++) g = 0.5 * (g + x / g);
  return g * s;
}

