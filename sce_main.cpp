/* Flycast PS4 \& PS5 port: starts the emulator on the console.
 *
 * This file is part of the Flycast PS4 \& PS5 port, and under the same license as
 * Flycast: the GNU General Public License, version 2 or (at your option) any
 * later version.
 */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include <SDL_main.h>


/* The main() of Flycast, see sce.cmake */
int flycast_main(int argc, char **argv);


/**
 * The first start makes a config that selects Vulkan and the whole screen.
 * SDL sets XDG_CONFIG_HOME, and creates that folder.
 **/
static void
init_config(void) {
  const char *config = getenv("XDG_CONFIG_HOME");
  char path[1024];
  FILE *file;

  if(!config) {
    return;
  }

  snprintf(path, sizeof(path), "%s/flycast", config);
  mkdir(path, 0755);

  snprintf(path, sizeof(path), "%s/flycast/emu.cfg", config);
  if((file=fopen(path, "wx"))) {
    fputs("[config]\npvr.rend = 4\n\n[window]\nfullscreen = yes\n", file);
    fclose(file);
  }
}


extern "C" int
SDL_main(int argc, char **argv) {
  int fd;

  /* Flycast's log goes to the kernel log */
  if((fd=open("/dev/console", O_WRONLY)) >= 0) {
    dup2(fd, STDOUT_FILENO);
    dup2(fd, STDERR_FILENO);
    close(fd);
  }

  init_config();

  return flycast_main(argc, argv);
}
