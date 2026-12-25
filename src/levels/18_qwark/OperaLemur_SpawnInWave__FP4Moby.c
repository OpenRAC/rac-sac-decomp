/* OperaLemur_SpawnInWave__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the lemur of a wave: one whose state holds the value 0xFF is destroyed,
 * any other takes a value from the moby it is linked to and gets the draw flags 2
 * unless the current verse is 4.
 */

typedef struct Moby Moby;

typedef struct LinkedState {
    char pad_00[0x18C];
    int field_18C;                  /* 0x18C */
} LinkedState;

typedef struct LinkedMoby {
    char pad_00[0x58];
    LinkedState *state;             /* 0x58 */
} LinkedMoby;

typedef struct LemurParams {
    char pad_00[0x34];
    LinkedMoby *link;               /* 0x34 */
} LemurParams;

typedef struct LemurState {
    char pad_00[0x30];
    int field_30;                   /* 0x30 */
    int field_34;                   /* 0x34 */
} LemurState;

struct Moby {
    char pad_00[0x54];
    LemurParams *params;            /* 0x54 */
    LemurState *state;              /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

extern void OperaShared_SpawnInWave__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int OperaController_GetCurrentVerse__Fv(void);

void OperaLemur_SpawnInWave__FP4Moby(Moby *self)
{
    LemurState *state = self->state;
    LemurParams *params = self->params;

    OperaShared_SpawnInWave__FP4Moby(self);
    if (state->field_30 == 0xFF) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        state->field_34 = params->link->state->field_18C;
        if (OperaController_GetCurrentVerse__Fv() != 4) {
            self->drawFlags = 2;
        }
    }
}
