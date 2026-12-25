/* OperaAlienLarge_SpawnInWave__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the large alien with its wave. An alien without a place in its controller is
 * destroyed; otherwise it takes a value from the moby it is linked to and
 * gets the draw flags of the current verse.
 */

typedef struct OperaAlienContent {
    char pad_00[0x30];
    int controllerIndex;                /* 0x30 */
    int field_34;                       /* 0x34 */
} OperaAlienContent;

/* State of the moby that the alien is linked to. */
typedef struct LinkedState {
    char pad_000[0x18C];
    int field_18C;                      /* 0x18C */
} LinkedState;

typedef struct OperaAlienParams {
    char pad_00[0x34];
    struct Moby *link;                  /* 0x34 */
} OperaAlienParams;

typedef struct Moby {
    char pad_00[0x54];
    OperaAlienParams *params;           /* 0x54 */
    void *state;                        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;           /* 0x74 */
} Moby;

extern void OperaShared_SpawnInWave__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int OperaController_GetCurrentVerse__Fv(void);

void OperaAlienLarge_SpawnInWave__FP4Moby(Moby *self)
{
    OperaAlienContent *content = self->state;
    OperaAlienParams *params = self->params;

    OperaShared_SpawnInWave__FP4Moby(self);
    if (content->controllerIndex == 0xFF) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    content->field_34 = ((LinkedState *)params->link->state)->field_18C;
    if (OperaController_GetCurrentVerse__Fv() == 4)
        self->drawFlags = 0xF7FE;
    else
        self->drawFlags = 0xFBFE;
}
