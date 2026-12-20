/* Alloc__13ApePs2MemHeapUiUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates an aligned block from the heap's dlmalloc space. When the heap is
 * flagged as locked, the shared heap semaphore is created on first use and
 * waited on before the allocation.
 */

struct SemaParam {
    int count;          /* 0x00 */
    int max_count;      /* 0x04 */
    int init_count;     /* 0x08 */
    int wait_threads;   /* 0x0C */
    unsigned attr;      /* 0x10 */
    unsigned option;    /* 0x14 */
};

struct ApePs2MemHeap {
    char pad_00[0x08];                  /* 0x00 */
    void *mspace_08;                    /* 0x08 dlmalloc space */
    unsigned char lock_0C;              /* 0x0C lock enabled */
};

extern int s_apePs2MemMutex;
extern int CreateSema(struct SemaParam *parameters);
extern int SignalSema(int id);
extern int WaitSema(int id);
extern void *dl_mspace_memalign(void *mspace, unsigned int alignment, unsigned int bytes);

void *Alloc__13ApePs2MemHeapUiUi(struct ApePs2MemHeap *self, unsigned int alignment, unsigned int size)
{
    struct SemaParam sema;

    if (self->lock_0C != 0) {
        if (s_apePs2MemMutex == -1) {
            sema.max_count = 1;
            sema.init_count = 0;
            s_apePs2MemMutex = CreateSema(&sema);
            SignalSema(s_apePs2MemMutex);
        }
        WaitSema(s_apePs2MemMutex);
    }
    return dl_mspace_memalign(self->mspace_08, alignment, size);
}
