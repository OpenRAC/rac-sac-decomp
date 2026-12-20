/* LevelMusic_Update__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides whether the level music should be considered active for a moby: a
 * flag in the state block vetoes it, a second flag forces it on, an optional
 * trigger volume is tested against the active player, and otherwise a range
 * test on a continue-point value decides; the final fallback is the moby's
 * own flag being clear.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_18D0F8.c.
 */
typedef struct LevelMusicState {
    int f0;               /* 0x00 */
    char pad_04[8];
    unsigned char f0C;    /* 0x0C */
} LevelMusicState;

typedef struct LevelMusicRange {
    int pad0;
    void *f4;             /* 0x04 trigger volume */
    int f8;               /* 0x08 low bound */
    int fC;               /* 0x0C high bound */
} LevelMusicRange;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char f45;    /* 0x45 */
    char pad_46[0xE];
    LevelMusicRange *f54; /* 0x54 */
    LevelMusicState *f58; /* 0x58 */
} Moby;

extern void *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(void *trigger, void *point);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(void *m, unsigned int *a, unsigned char *c);

int LevelMusic_Update__FP4Moby(Moby *self)
{
    LevelMusicState *st;
    LevelMusicRange *r;
    unsigned char v;
    int ok;

    st = self->f58;
    r = self->f54;
    if (st->f0C != 0)
        return 0;
    if (st->f0 != 0)
        return 1;
    if (r->f4 != 0)
        return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(r->f4, (char *)g_pActivePlayer + 0x30);
    if (r->f8 >= 0 && r->fC >= 0) {
        ok = 0;
        v = 0;
        if (LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(0, 0, &v) != 0) {
            ok = !(v < r->f8 || r->fC < v);
        }
        return ok;
    }
    return self->f45 == 0;
}
