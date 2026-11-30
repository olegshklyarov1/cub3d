#include "../../includes/cub3d.h"
#include <fcntl.h>

int check_path(t_cub cub) {
  int i, fd;

  i = 0;
  while (i < 4) {
    fd = open(cub.tex[i].path, O_RDONLY);
    if (fd != -1) {
      return (0);
    }
    close(fd);
    i++;
  }
  return (1);
}
