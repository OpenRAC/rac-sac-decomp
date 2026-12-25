/* ReleaseSaveDataBuffer__14MemCardManager -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the two save buffers and clears their pointers. Game mode 12 gives them
 * back to memory pool 0, every other mode to pool 3.
 */

typedef struct MemCardManager {
    char pad_00[0x6E4];
    void *saveInfo;                 /* 0x6E4 */
    void *saveData;                 /* 0x6E8 */
} MemCardManager;

typedef struct GameMode {
    unsigned int mode;
    unsigned int previous;
    int argument;
} GameMode;

extern GameMode UPDATE_GetGameMode__Fv(void);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

static __inline__ int IsGameMode(unsigned int mode)
{
    return UPDATE_GetGameMode__Fv().mode == mode;
}

void ReleaseSaveDataBuffer__14MemCardManager(MemCardManager *self)
{
    if (self->saveInfo != 0) {
        if (!IsGameMode(12))
            _Free__6ApeMemPv10ApeMemPool(self->saveInfo, 3);
        else
            _Free__6ApeMemPv10ApeMemPool(self->saveInfo, 0);
        self->saveInfo = 0;
    }
    if (self->saveData != 0) {
        if (!IsGameMode(12))
            _Free__6ApeMemPv10ApeMemPool(self->saveData, 3);
        else
            _Free__6ApeMemPv10ApeMemPool(self->saveData, 0);
        self->saveData = 0;
    }
}
