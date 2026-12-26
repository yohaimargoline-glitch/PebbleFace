#include <pebble.h>
#include "names.h"

// Index : NM_COUNT adresses sur 2 octets (little-endian) au debut de la ressource,
// puis les textes UTF-8 termines par un zero. On ne lit que l'entree demandee.
size_t nm_get(int idx, char *buf, size_t n) {
  if (n == 0) return 0;
  buf[0] = 0;
  if (idx < 0 || idx >= NM_COUNT) return 0;
  ResHandle rh = resource_get_handle(RESOURCE_ID_NAMES);
  uint8_t o[2];
  if (resource_load_byte_range(rh, (uint32_t)idx * 2, o, 2) != 2) return 0;
  uint32_t start = (uint32_t)o[0] | ((uint32_t)o[1] << 8);
  size_t i = 0;
  while (i < n - 1) {
    uint8_t c = 0;
    if (resource_load_byte_range(rh, start + i, &c, 1) != 1 || c == 0) break;
    buf[i++] = (char)c;
  }
  buf[i] = 0;
  return i;
}
