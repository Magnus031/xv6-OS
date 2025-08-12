#include "types.h"
#include "spinlock.h"
#include "riscv.h"
#include "memlayout.h"
#include "defs.h"

struct ref_struct {
  struct spinlock lock;
  int ref_counts[PHYSTOP/PGSIZE];
} ref_count_array;


void increase(uint64 pa) {
  acquire(&ref_count_array.lock);
  ref_count_array.ref_counts[pa / PGSIZE]++;
  release(&ref_count_array.lock);
}

// return the previous value of the reference count
uint64 decrease(uint64 pa) {
  acquire(&ref_count_array.lock);
  uint64 t = --ref_count_array.ref_counts[pa / PGSIZE];
  release(&ref_count_array.lock);
  return t;
}
