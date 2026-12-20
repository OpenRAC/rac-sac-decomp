/* AddTask__14MemCardManageri -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a task record to the memory card manager's task list: the index's
 * entry is copied into the next slot's leading word, the slot's 64-byte
 * buffer is cleared, the slot's flag is reset and the count is advanced.
 */

typedef struct MemCardManager {
    unsigned char pad_00[0x64];  /* 0x00 */
    int table[172];              /* 0x64: indexed by the task index */
    int count;                   /* 0x314 */
    unsigned char pad_318[0x4];  /* 0x318 */
    unsigned char flag;          /* 0x31C */
} MemCardManager;

extern void *memset(void *, int, unsigned int);

void AddTask__14MemCardManageri(MemCardManager *self, int idx)
{
    unsigned char *base = (unsigned char *)self;

    *(int *)(base + self->count * 68 + 0xF4) = self->table[idx];
    memset(base + self->count * 68 + 0xF8, 0, 0x40);
    self->flag = 0;
    self->count = self->count + 1;
}
