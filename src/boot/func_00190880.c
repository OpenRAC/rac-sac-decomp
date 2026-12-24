/* func_00190880 -- 188 bytes.
 *
 * A function of the boot executable at 0x00190880; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates an array of elements and clears it. Up to nine words are cleared
 * one by one, larger blocks with memset. It follows calloc of newlib
 * libc/stdlib/mallocr.c, which is Doug Lea malloc 2.6.4, a version released to
 * the public domain.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_calloc_r.c.
 */

typedef unsigned int size_t;

struct _reent;

extern void *func_0018C860 (struct _reent *, size_t);
extern void *func_001848AC (void *, int, size_t);

#define SIZE_SZ 4
#define PREV_INUSE 1
#define IS_MMAPPED 2

#define chunksize(p) ((p)[1] & ~(PREV_INUSE | IS_MMAPPED))

#define MALLOC_ZERO(charp, nbytes) \
do { \
  size_t mzsz = (nbytes); \
  if (mzsz <= 9*sizeof (mzsz)) { \
    size_t *mz = (size_t *) (charp); \
    if (mzsz >= 5*sizeof (mzsz)) { *mz++ = 0; \
                                   *mz++ = 0; \
      if (mzsz >= 7*sizeof (mzsz)) { *mz++ = 0; \
                                     *mz++ = 0; \
        if (mzsz >= 9*sizeof (mzsz)) { *mz++ = 0; \
                                       *mz++ = 0; }}} \
                                   *mz++ = 0; \
                                   *mz++ = 0; \
                                   *mz   = 0; \
  } else func_001848AC ((charp), 0, mzsz); \
} while (0)

void *
func_00190880 (struct _reent *ptr, size_t n_elements, size_t elem_size)
{
  size_t sz = n_elements * elem_size;
  size_t *p;
  void *mem;
  size_t csz;

  mem = func_0018C860 (ptr, sz);
  if (mem == 0)
    return 0;
  p = (size_t *) ((char *) mem - 2 * SIZE_SZ);
  csz = chunksize (p);
  MALLOC_ZERO (mem, csz - SIZE_SZ);
  return mem;
}
