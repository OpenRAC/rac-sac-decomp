/* Free__13ApePs2MemHeapPv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees a block into the heap's dlmalloc mspace, holding the heap
 * semaphore around the call when the heap is marked as locked.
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
    char pad_00[0x8];
    void *mspace;       /* 0x08 */
    unsigned char locked; /* 0x0C */
};

extern int s_apePs2MemMutex;
extern int CreateSema(struct SemaParam *parameters);
extern int SignalSema(int sema);
extern int WaitSema(int sema);
extern void dl_mspace_free(void *mspace, void *ptr);

void Free__13ApePs2MemHeapPv(struct ApePs2MemHeap *self, void *ptr)
{
    struct SemaParam parameters;

    if (self->locked) {
        if (s_apePs2MemMutex == -1) {
            parameters.max_count = 1;
            parameters.init_count = 0;
            s_apePs2MemMutex = CreateSema(&parameters);
            SignalSema(s_apePs2MemMutex);
        }
        WaitSema(s_apePs2MemMutex);
    }
    dl_mspace_free(self->mspace, ptr);
    if (self->locked) {
        SignalSema(s_apePs2MemMutex);
    }
}
