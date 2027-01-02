/* LoomBloom_Spawn__FPC7MATRIX4P4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a loom bloom at the given place for its tangle vine and starts its opening
 * animation.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                              /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct LoomBloomState {
    Moby *vine;                             /* 0x00 */
    float emitTime;                         /* 0x04 */
    int unk_08;                             /* 0x08 */
} LoomBloomState;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int group);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

void LoomBloom_Spawn__FPC7MATRIX4P4Moby(const MATRIX4 *matrix, Moby *vine)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD82C6068, 0xD82C6068, matrix, 0);

    if (moby != 0) {
        LoomBloomState *state = moby->state;

        state->vine = vine;
        state->emitTime = 0.0f;
        MOBY_SnapMobyAnim__FP4MobyUif(moby, 1, state->emitTime);
        moby->mode = 0;
        moby->timer = 18.0f;
        state->unk_08 = 200;
    }
}
