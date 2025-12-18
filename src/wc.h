#ifndef WC_H
#define WC_H

#include <stdlib.h>

struct Res{size_t lines, words, bytes;};

int read_file(char *path, char **read_string);
int internal_wc(char* path, struct Res* result);
void prettify_wc(struct Res *result, const char *path);


#endif
