#ifndef ARENA_H_
#define ARENA_H_
#include <assert.h>
#include <memory.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

/**
 * @brief Arena allocator structure
 *
 * Iterface:
 * - arena_init
 * - arena_alloca
 * - arena_reset
 * - arena_destroy
 */
typedef struct {
  unsigned char *start;
  unsigned char *current;
  unsigned char *end;
} Arena;

/**
 * @brief Initialize the arena allocator
 *
 * aligns to the page size if necessary
 *
 * @param arena A pointer to the arena
 * @param size a max size of the arena (will be alligned to the page size)
 */
void arena_init(Arena *arena, size_t size) {
  assert(arena != NULL);

  const int page_size_minus_one = sysconf(_SC_PAGE_SIZE) - 1;
  const int real_size =
      ((int)size + page_size_minus_one) & ~page_size_minus_one;

  arena->start = mmap(NULL, real_size, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  assert(arena->start != MAP_FAILED);

  arena->end = arena->start + real_size;
  arena->current = arena->start;
#if !defined(NDEBUG) && defined(POISON_MEMORY)
  memset(arena->start, 0xCD, arena->end - arena->start);
#endif
}

/**
 * @brief check if alignment is a power of 2
 *
 * @param alignment The alignment to chech
 * @returns 1 if is a power of 2 0 if it is not
 */
char is_valid_alignment(size_t alignment) {
  return (alignment != 0 && (alignment & (alignment - 1)) == 0);
}

/**
 * @brief Allocate space on the arena allocator
 *
 * @param arena a pointer to the arena
 * @param size The size of the allocation
 * @param alignment the allignment to use for the allocation
 *
 * @returns the pointer to the allocated area. Returns NULL if alignment is
 * invalid or there is not enough size
 */
void *arena_alloc(Arena *arena, size_t size, size_t alignment) {
  assert(arena != NULL);
  if (!is_valid_alignment(alignment))
    return NULL;
  const size_t alignment_minus_one = alignment - 1;
  void *real_current =
      arena->start +
      (((size_t)(arena->current - arena->start) + alignment_minus_one) &
       ~alignment_minus_one);
  if (real_current + size > (void *)arena->end)
    return NULL;
#if !defined(NDEBUG) && defined(POISON_MEMORY)
  memset(arena->current, 0x5A, real_current - (void *)arena->current);
  memset(real_current, 0xCC, size);
#endif
  arena->current = real_current + size;
  return real_current;
}

/**
 * @brief resets arena to having no values
 *
 * @param arena A pointer to the arena
 */
void arena_reset(Arena *arena) {
  assert(arena != NULL);
  arena->current = arena->start;
}
/**
 * @brief destroys the whole arena
 *
 * @param arena The arena to destroy
 */
void arena_destroy(Arena *arena) {
  assert(arena != NULL);
  munmap(arena->start, arena->end - arena->start);
}

#endif
