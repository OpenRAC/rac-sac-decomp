/* MoneyClipLure_Create__FP4Moby -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a money clip lure. When no object is free, the active lure with the
 * smallest timer is phased out and recycled; its state is cleared either way.
 */

typedef struct LureState {
    int targets[16];       /* 0x00 */
    int targetCount;       /* 0x40 */
    char pad_44[0x94];
    unsigned int sound;    /* 0xD8 */
    unsigned char unk_DC;  /* 0xDC */
} LureState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;    /* 0x45 */
    char pad_46[0x12];
    LureState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;           /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;           /* 0x0C */
    char pad_10[0x2C];
    int numMobys;          /* 0x3C */
} MobyType;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *m, int n);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MoneyClipLure_PhazeOut__FP4Moby(Moby *self);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern unsigned int G_invalidSoundHandle;

Moby *MoneyClipLure_Create__FP4Moby(Moby *owner)
{
    Moby *lure = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x940D598D, 0x940D598D, 0, 0);

    if (lure == 0) {
        MobyType *type = MOBY_GetType__FUi(0x940D598D);

        if (type != 0) {
            Moby *moby = type->mobys;
            Moby *end = moby + type->numMobys;
            float lowest = 2147483904.0f;

            for (; moby != end; moby++) {
                if (moby->mode != 1 && moby->timer < lowest) {
                    lowest = moby->timer;
                    lure = moby;
                }
            }
        }
        if (lure != 0) {
            LureState *state = lure->state;
            unsigned int i;

            MoneyClipLure_PhazeOut__FP4Moby(lure);
            for (i = 0; i < 16; i++) {
                state->targets[i] = 0;
            }
            state->targetCount = 0;
            state->unk_DC = 0;
            if (state->sound != 0) {
                MOBY_StopSound__FUi(state->sound);
                state->sound = G_invalidSoundHandle;
            }
            lure->mode = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(lure, 1, 0.0f);
        }
    }
    return lure;
}
