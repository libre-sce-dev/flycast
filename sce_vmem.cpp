/* Flycast PS4 \& PS5 port: the address space of the Dreamcast.
 *
 * This file is part of the Flycast PS4 \& PS5 port, and under the same license as
 * Flycast: the GNU General Public License, version 2 or (at your option) any
 * later version.
 */

#include <sys/mman.h>

#include "hw/sh4/sh4_if.h"
#include "oslib/virtmem.h"

#define MAP_ANON_FIXED (MAP_PRIVATE | MAP_ANON | MAP_FIXED)


extern "C" int sceKernelReserveVirtualRange(void **addr, size_t len, int flags,
                                            size_t alignment);


/**
 * The mmap() of posix_vmem.cpp, see sce.cmake. The kernel refuses large mappings
 * without access, so the address space is reserved instead. mprotect() does not
 * map memory in it, so the SH4 context at its start is mapped here.
 **/
extern "C" void *
sce_mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset) {
  const size_t fpcb_size = sizeof(Sh4RCB::fpcb);

  if(prot != PROT_NONE) {
    return mmap(addr, len, prot, flags, fd, offset);
  }

  if(sceKernelReserveVirtualRange(&addr, len, 0, 0x10000)) {
    return MAP_FAILED;
  }

  if(mmap((u8 *)addr + fpcb_size, sizeof(Sh4RCB) - fpcb_size,
          PROT_READ | PROT_WRITE, MAP_ANON_FIXED, -1, 0) == MAP_FAILED) {
    munmap(addr, len);
    return MAP_FAILED;
  }

  return addr;
}


namespace virtmem {

void
reset_mem(void *ptr, unsigned size) {
  munmap(ptr, size);
  verify(!sceKernelReserveVirtualRange(&ptr, size, MAP_FIXED, 0));
}


void
ondemand_page(void *addr, unsigned size) {
  verify(mmap(addr, size, PROT_READ | PROT_WRITE, MAP_ANON_FIXED, -1, 0) == addr);
}

}
