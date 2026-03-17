#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  hashmap_t *map = hm_create(64, free);
  char word[128];

  while (fscanf(file, "%127s", word) == 1) {
    int *word_count = hm_get(map, word);
    if (word_count != NULL) {
      (*word_count)++;
    } else {
      int *count = malloc(sizeof(int));

      if (count) {
        *count = 1;
        hm_set(map, word, count);
      }
    }
  }

  // analysis output
  const char **keys = hm_get_keys(map);
  if (keys) {
    for (int i = 0; keys[i] != NULL; i++) {
      int *count = hm_get(map, keys[i]);
      if (count != NULL) {
        printf("%-20s : %d\n", keys[i], *count);
      }
    }
    free(keys);
  }

  // cleanup
  fclose(file);
  hm_destroy(map);

  return 0;
}
