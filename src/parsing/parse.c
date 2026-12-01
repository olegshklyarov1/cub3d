#include "../../includes/cub3d.h"

int check_extension(const char *path) {
  int len;

  len = ft_strlen(path);
  if (len < 4)
    return (0);
  return (ft_strncmp(path + len - 4, ".cub", 4) == 0);
}

int find_map(char *line) {
  int i;
  int valid;

  i = 0;
  valid = 0;
  while (line[i]) {
    if (line[i] == '0' || line[i] == '1' || line[i] == 'N' || line[i] == 'S' ||
        line[i] == 'E' || line[i] == 'W')
      valid = 1;
    else if (line[i] != ' ' && line[i] != '\n')
      return (0);
    i++;
  }
  return (valid);
}

/* potentielment ajouter un strlen qui verifie le dernier caracter ou ligne*/
int count_map(const char *path, int *height, int *width) {
  char *line;
  int fd, len;

  len = 0;
  *height = 0;
  *width = 0;
  fd = open(path, O_RDONLY);
  if (fd == -1)
    return (0);
  line = get_next_line(fd);
  while (line && !find_map(line)) {
    free(line);
    line = get_next_line(fd);
  }
  while (line) {
    len = ft_strlen(line);
    if (len > 0)
      if (line[len - 1] == '\n')
        len = len - 1;
    if (len > *width)
      *width = len;
    (*height)++;
    free(line);
    line = get_next_line(fd);
  }
  close(fd);
  return (1);
}

void free_map(t_map *map) {
  int y;

  if (!map || !map->grid)
    return;
  y = 0;
  while (y < map->height) {
    free(map->grid[y]);
    y++;
  }
  free(map->grid);
  map->grid = NULL;
  map->height = 0;
  map->width = 0;
}
int cpy_map(t_map *map, char *line, int i) {
  int n;
  int len;

  n = 0;
  len = ft_strlen(line);
  if (len > 0 && line[len - 1] == '\n')
    len--;
  map->grid[i] = malloc(sizeof(char) * (map->width + 1));
  if (!map->grid[i])
    return (0);
  ft_memcpy(map->grid[i], line, len);
  while (n + len < map->width) {
    map->grid[i][len + n] = ' ';
    n++;
  }
  map->grid[i][len + n] = '\0';
  return (1);
}
int fill_grid(t_map *map, int fd) {
  char *line;
  int i;

  i = 0;
  line = get_next_line(fd);
  while (line && !find_map(line)) {
    free(line);
    line = get_next_line(fd);
  }
  while (line && i < map->height) {
    if (!cpy_map(map, line, i)) {
      free(line);
      close(fd);
      return (0);
    }
    free(line);
    line = get_next_line(fd);
    i++;
  }
  free(line);
  close(fd);
  if (i != map->height)
    return (0);
  return (1);
}
t_map load_map(const char *path) {
  int height;
  int width;
  int fd;
  t_map map;

  init_map(&map);
  if (!count_map(path, &height, &width))
    return (map);
  map.height = height;
  map.width = width;
  map.grid = calloc(map.height, sizeof(char *));
  if (!map.grid)
    return (init_map(&map), map);
  fd = open(path, O_RDONLY);
  if (fd == -1)
    return (free_map(&map), init_map(&map), map);
  if (!fill_grid(&map, fd))
    return (free_map(&map), init_map(&map), map);
  return (map);
}

void free_all(t_cub *cub) {
  free_map(&cub->map);
  free_tex(cub);
}
int pars_cub(t_cub *cub, char *path) {
  if (!check_extension(path))
    return (write(2, "Error\nMap must have .cub extension\n", 35), 0);
  cub->map = load_map(path);
  if (!cub->map.grid)
    return (write(2, "Error\nCannot load map\n", 22), 0);
  if (!check_chars(cub->map)) {
    free_all(cub);
    return (write(2, "Error\nInvalid map characters\n", 29), 0);
  }
  if (!find_player(&cub->player, &cub->map)) {
    free_all(cub);
    return (write(2, "Error\nNo Player Found\n", 22), 0);
  }
  if (!check_map(cub)) {
    free_all(cub);
    return (write(2, "Error\nNeed closed map\n", 22), 0);
  }
  if (!prcs_conf(cub, path)) {
    free_all(cub);
    return (write(2, "Error\nNo valid conf\n", 20), 0);
  }
  if (!check_path(*cub)) {
    free_all(cub);
    return (write(2, "Error\nno valid texture\n", 23), 0);
  }
  return (1);
}
