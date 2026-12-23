/* AllocateSaveDataBuffer__14MemCardManager -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the two save buffers that do not exist yet: the small one, which is
 * cleared, and the one for the whole save.
 */

typedef struct MemCardManager {
    char pad_00[0x6E4];
    void *saveInfo;                 /* 0x6E4 */
    void *saveData;                 /* 0x6E8 */
} MemCardManager;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);

void AllocateSaveDataBuffer__14MemCardManager(MemCardManager *self)
{
    if (self->saveInfo == 0) {
        self->saveInfo = _Alloc__6ApeMemUi10ApeMemPooli(0xAC, 0, 16);
        memset(self->saveInfo, 0, 0xAC);
    }
    if (self->saveData == 0)
        self->saveData = _Alloc__6ApeMemUi10ApeMemPooli(0x6EB80, 0, 16);
}
