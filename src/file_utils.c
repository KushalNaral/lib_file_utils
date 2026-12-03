#include "file_utils.h"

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
