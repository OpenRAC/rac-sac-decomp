/* Reset__13CensorBarType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills and detaches every censor bar of the pool and clears the count of active ones.
 */

struct Moby;

typedef struct CensorBarMethod {
    short offset;
    short pad_02;
    void (*call)(void *self, struct Moby *moby);
} CensorBarMethod;

typedef struct CensorBarDetachMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, struct Moby *moby);
} CensorBarDetachMethod;

typedef struct CensorBarTable {
    CensorBarMethod slot0;
    CensorBarMethod postAnimCallback; /* 0x08 */
    CensorBarMethod killEffect;     /* 0x10 */
    CensorBarMethod attachEffect;   /* 0x18 */
    CensorBarDetachMethod detachEffect; /* 0x20 */
} CensorBarTable;

typedef struct CensorBar {
    char pad_00[0x8];
    const CensorBarTable *table;    /* 0x08 */
    char pad_0C[0x4];
    struct Moby *moby;          /* 0x10 */
} CensorBar;

extern CensorBar D_L21_003D0EB0[14];
extern int D_L21_0028F1D4;

void Reset__13CensorBarType(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        CensorBar *it = &D_L21_003D0EB0[i];

        it->table->killEffect.call((char *)it + it->table->killEffect.offset, it->moby);
        it->table->detachEffect.call((char *)it + it->table->detachEffect.offset, it->moby);
    }
    D_L21_0028F1D4 = 0;
}
