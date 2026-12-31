/* Flycast PS4 \& PS5 port: the address space of the Dreamcast.
 *
 * This file is part of the Flycast PS4 \& PS5 port, and under the same license as
 * Flycast: the GNU General Public License, version 2 or (at your option) any
 * later version.
 */

#include <sys/mman.h>

#include "oslib/virtmem.h"

#define MAP_ANON_FIXED (MAP_PRIVATE | MAP_ANON | MAP_FIXED)


namespace virtmem {

void
reset_mem(void *ptr, unsigned size) {
  verify(mmap(ptr, size, PROT_NONE, MAP_ANON_FIXED, -1, 0) == ptr);
}

}
