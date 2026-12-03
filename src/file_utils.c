#include "file_utils.h"

#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 4096

// just reads the file into the std with a fixed buffer size
int file_read_to_std(const char *filePath) {

  FILE *file = fopen(filePath, "r");

  if (file == NULL) {
    perror("fopen");
    return -1;
  }

  unsigned char buffer[MAX_BUFFER_SIZE];
  size_t bytesRead;

  while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
    // this is where the main processing happens
    // if the total written bytes doesnt match this then we throw error
    if (fwrite(buffer, 1, bytesRead, stdout) != bytesRead) {
      perror("fwrite");
      fclose(file);
      return -1;
    }
  }

  if (ferror(file)) {
    perror("ferror");
    fclose(file);
    return -1;
  }

  fclose(file);
  return 0;
}

/*
 * loads a file on dynamic allocated memory
 *
 * on succes :
 *      content has the said file data
 *      length has the number of bytes read
 *
 * on error:
 *      we return appropriate error with code -1
 *
 * remember the caller is responsible to free the memory of the *content
 * */
int file_load(const char *filePath, char **content, size_t *length) {

  if (filePath == NULL || content == NULL || length == NULL) {
    return -1;
  }

  *content = NULL;
  *length = 0;

  FILE *file = fopen(filePath, "rb");

  if (file == NULL) {
    perror("fopen");
    return -1;
  }

  size_t capacity = MAX_BUFFER_SIZE;
  size_t totalRead = 0;

  char *buffer = malloc(capacity + 1);

  if (buffer == NULL) {
    perror("malloc");
    fclose(file);
    return -1;
  }

  if (capacity > (SIZE_MAX - 1) / 2) {
    free(buffer);
    fclose(file);
    return -1;
  }

  while (1) {
    // if buffer is full
    if (totalRead == capacity) {

      // prevent overflow
      if (capacity > MAX_BUFFER_SIZE / 2 - 1) {
        free(buffer);
        fclose(file);
        return -1;
      }

      // if capcaity is not enought we double the capacity
      capacity *= 2;

      char *newBuffer = realloc(buffer, capacity + 1);

      if (newBuffer == NULL) {
        perror("realloc");
        free(buffer);
        fclose(file);
        return -1;
      }
      buffer = newBuffer;
    }

    // most imp concept
    // since we already read the buffersize and added new buffer ie lets say
    // this buffer reading = 4096 total read = 100 we double the capacity to
    // this right 8192, now when we read the stream again where do we read from?
    // we actually have this then buffer which is 4096 + 100 so we actually
    // start reading from the 4196 1 is so we read each element in bytes, so we
    // read exactly tht amount of bytes, ie we read lets say signature as such
    // fread(buffer, 1,100,file) => we are reading into buffer from file 1 byte
    // data of 100 charactes limit = 100 bytes read
    // fread(buffer, 2,1000,file) => we are reading into buffer from file 2 byte
    // data of 1000 charactes limit = 2000 bytes read basically the capacity -
    // totalRead tells us how many element we can read capacity = 4096 totalRead
    // = 100 then we can only read upto 3996 of available space to read right
    // before we increase the buffer limit again file is just the stream of data
    // where we read from
    size_t bytesRead = fread(buffer + totalRead, 1, capacity - totalRead, file);
    totalRead += bytesRead;

    if (bytesRead == 0) {
      if (ferror(file)) {
        perror("fread");
        free(buffer);
        fclose(file);
        return -1;
      }
      break;
    }
  }

  buffer[totalRead] = '\0';

  if (fclose(file) == EOF) {
    perror("fclose");
    free(buffer);
    return -1;
  }

  *content = buffer;
  *length = totalRead;

  return 0;
}

int file_load_numbers(const char *filePath, int **numbers, size_t *length) {

  if (filePath == NULL || numbers == NULL || length == NULL) {
    return -1;
  }

  *numbers = NULL;
  *length = 0;

  char *content = NULL;
  size_t contentLength = 0;

  if (file_load(filePath, &content, &contentLength) != 0) {
    return -1;
  }

  // initial int array
  size_t capacity = 8;
  size_t count = 0;

  int *numberArr = malloc(capacity * sizeof(int));

  if (numberArr == NULL) {
    free(content);
    return -1;
  }

  // tracking position in current string
  char *current = content;

  // parsing
  while (*current != '\0') {
    char *end;
    errno = 0;

    // input to num, how this works is imp here
    // the current here is the start point for the readable converted int , the
    // end is where the parsing stopped lets say 123\n456 -> then it reads till
    // 3 for numberArr[0] then points the end pointer at \n then we continue the
    // loop again if the end is same as current ie this is in this case
    // 123\nhello\n456 the hello gets parsed but there is no int conversion so
    // it gets pointed to here again and then we read this again so here the
    // current is the end right since the strtol points the end here if this is
    // missing we have an infinite loop ( i know we can just increase the count
    // do some shennanigans but i dont know how to yet) then we have the
    // capacity line right how that works is we define an initial int capacity,
    // but lets say we reach the limit here since our count is increasing then
    // we realoc into a new temp var and then make sure the numberArr is the
    // temp var then finally we for the index(that is count) we add the
    // converted number there and then point the current into the new line
    long value = strtol(current, &end, 10);

    if (end == current) {

      if (*current == '\0') {
        break;
      }

      if (*current == ' ' || *current == '\t' || *current == '\n' ||
          *current == '\r') {
        current++;
        continue;
      }

      free(numberArr);
      free(content);
      return -1;
    }

    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
      free(numberArr);
      free(content);
      return -1;
    }

    // we grwo the capacity
    if (count == capacity) {
      if (capacity > (size_t)-1 / 2 / sizeof(int)) {
        free(numberArr);
        free(content);
        return -1;
      }

      capacity *= 2;

      // using temp so that we dont lose original data and have a memory leak in
      // case when doing numberArr = realloc()
      int *temp = realloc(numberArr, capacity * sizeof(int));

      if (temp == NULL) {
        free(numberArr);
        free(content);
        return -1;
      }

      numberArr = temp;
    }

    numberArr[count] = (int)value;
    count++;

    current = end;
  }

  free(content);

  *numbers = numberArr;
  *length = count;

  return 0;
}
