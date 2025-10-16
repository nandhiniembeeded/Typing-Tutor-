/* tutor.h */
#ifndef TUTOR_H
#define TUTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LEN 64
#define DEFAULT_ROUNDS 10

void chomp(char *s);
int matching_prefix_len(const char *a, const char *b);
void play_typing_tutor(void);

#endif
