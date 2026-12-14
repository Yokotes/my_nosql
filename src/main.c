#include <stdio.h>
#include "core/hashmap.h"
#include "core/hashmap_array.h"
#include "core/debug.h"

int main(void) {
  Hash_Map hm;
  Entry entry;

  hashmap_init(&hm);

  // Pushing data to array;
  hashmap_array_push(&hm, "first elem");
  hashmap_array_push(&hm, "second elem");
  hashmap_array_push(&hm, "third elem");
  hashmap_array_push(&hm, "fourth elem");

  hashmap_dump(&hm);
  printf("\n");
  
  // TODO: For some reason it isnt working;
  // Unshifting some elements;
//  hashmap_array_unshift(&hm, "unshifted");
//  hashmap_array_unshift(&hm, "another unshifted");

//  hashmap_dump(&hm);
//  printf("\n");

  // Poping element;
  entry = hashmap_array_pop(&hm);
  printf("Popped elem: %s => %s\n", entry.key, entry.value);
  hashmap_dump(&hm);
  printf("\n");

  // TODO: Also not working;
  // Shifting element;
//  entry = hashmap_array_shift(&hm);
//  printf("Shifted elem: %s => %s\n", entry.key, entry.value);
//  hashmap_dump(&hm);
//  printf("\n");

  // TODO: Here too;
  // Getting element by index;
//  entry = hashmap_array_at(&hm, 0);
//  printf("Getted elem: %s => %s\n", entry.key, entry.value);
//  printf("\n");

  // Clearing array;
  hashmap_array_clear(&hm);
  hashmap_dump(&hm);
  printf("\n");

  hashmap_free(&hm);

  return 0;
} 
