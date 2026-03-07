#include "string.h"
#include "memory.h"
#include <string.h>
#include <stdio.h>



void init_string(string *s){
  s->arr = NULL;
  s->capacity = 0;
  s->len = 0;
}
//because malloc/realloc use size_t
size_t len_str(const string *s){
  return s->len; 
}

size_t capacity_str(const string *s){
  return s->capacity;
}

const char* str(const string *s){
  return s->arr;
}
char char_at(const string *s, size_t index){
  if (index >= s->len){
    perror("Index out of bounds");
    return '\0';
  } 
  return s->arr[index];
}



size_t grow_capacity(size_t old_capacity){
  return ((old_capacity+1 < 8) ? 8 : (old_capacity * 2));
}

void add_char(string *s, char data){
  if (s->capacity < s->len + 2){
    size_t new_capacity = grow_capacity(s->capacity);
    char *tmp = allocate(s->arr, new_capacity);
    if (!tmp){
      return;
    }
    s->arr = tmp;
    s->capacity = new_capacity;
  }
  s->arr[s->len++] = data;
  s->arr[s->len] = '\0';
}


ssize_t find(const string *s, char c){
  for(size_t i = 0; i < s->len; i++){
    if(s->arr[i] == c){
      return (ssize_t)i;
    }
  }
  return -1;
}

void clear(string *s){
  if(!s || is_empty(s)){
    return;
  }
  else if(s->arr[0] != '\0'){
    //before we were freeing the memory which could've led to the buffer pointer being lost, now we are just resetting the values
    s->arr[0] = '\0';
    s->len = 0;
  }
}

void add_string(string *s,const char *data){
  // int old_capacity = s->capacity;
  // if(old_capacity < s->len+1){
  //   s->capacity = grow_capacity(old_capacity);
  //   s->arr = allocate(s->arr, sizeof(char) * old_capacity, sizeof(char) * s->capacity); 
  // }
  for(size_t i = 0;data[i] != '\0';i++){
    add_char(s, data[i]);
  }
  
}

bool cmp_string(const string *s1,const string *s2){
  if(s1->len != s2->len){
    return false;
  }
  else{
    for(size_t i = 0; i < s1->len; i++){
      if(s1->arr[i] != s2->arr[i]){
        return false;
      }
    }
  }
  return true;
}

void concat(string *s1,const string *s2){
  add_string(s1, s2->arr);
}

void free_string(string *s){
  //arr set to NULL, len is reset to 0, capacity is reset to 0
  free(s->arr);//better to use free than calling allocate with size 0
  s->arr = NULL;
  s->len = 0;
  s->capacity = 0;
}

void print_string(const string *s){
  printf("{ len: %zu, capacity: %zu, content: %s } \n", s->len, s->capacity, s->arr?s->arr:"NULL");
}

bool is_empty(const string *s){
  return s->len == 0;//cleared string is also empty
}

bool is_ascii(char c){
  return 'a' <= c && c <= 'z' || 'A' <= c && c <= 'Z' || '0' <= c && c <= '9';
}