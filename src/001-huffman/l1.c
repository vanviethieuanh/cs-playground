// **Level 1 — The textbook Huffman (⭐⭐)**
// In-memory ASCII string encoding. Count frequencies, build tree, generate
// codes, print bitstream. ~200–400 lines.

#include <alloca.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

typedef struct {
  uint64_t *data;
  uint64_t len; // how many bits to read from buffer
} CompressedString;

typedef struct {
  uint64_t value;
  uint64_t code_length;
} EncodedCharacter;

// Only ABCD string should be provided, an invalid character will return NULL
// ptr
CompressedString *compress(char *data, uint64_t length) {
  uint64_t counts[] = {0, 0, 0, 0};

  for (int i = 0; i < length; i++) {
    if (data[i] < 'A' || data[i] > 'D')
      return NULL;
    counts[data[i] - 'A'] += 1;
  }

  EncodedCharacter values[4] = {{0b0, 1}, {0b0, 2}, {0b110, 3}, {0b111, 3}};
  EncodedCharacter map[4] = {};
  for (int i = 0; i < 4; i++) {
    uint64_t imax = 0;
    for (int j = 0; j < 4; j++) {
      if (counts[imax] < counts[j]) {
        imax = j;
      }
    }

    map[imax] = values[i];
    counts[imax] = 0;
  }

  CompressedString *result = malloc(sizeof(CompressedString));
  result->len = 0;
  result->data = malloc(sizeof(uint64_t));

  uint64_t allocated = 1;
  for (int i = 0; i < length; i++) {
    EncodedCharacter *mapped = map + (data[i] - 'A');

    if (allocated * sizeof(uint64_t) * 8 < result->len + mapped->code_length) {
      allocated += 1;

      uint64_t *temp = realloc(result->data, allocated * sizeof(uint64_t));
      if (temp == NULL) {
        printf("Failed allocate new memory!\n");
        free(result->data);
        free(result);
        return NULL;
      }

      result->data = temp;
    }
  }
}
