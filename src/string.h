#ifndef SRC_STRING_H

#define SRC_STRING_H

#include <stdlib.h>
#include <stdbool.h>
#include <sys/types.h>
typedef struct{
  char* arr;
  size_t len;
  size_t capacity;
}string;

void init_string(string *s);

void add_char(string *s, char data);

void free_string(string *s);

void print_string(const string *s);

size_t len_str(const string *s);

size_t capacity_str(const string *s);

//returns char at index 
char char_at(const string *s, size_t index);

//Returns string as a string literal(char *s)
const char* str(const string *s);

bool is_empty(const string *s);

ssize_t find(const string *s, char c);

void add_string(string *s,const char *data);

void concat(string *s1,const string *s2);

//Clear the content of the string but leaves the capacity
void clear(string *s);

bool cmp_string(const string *s1, const string *s2);

bool is_ascii(char c);

#endif
