/* DanceRose_CountessRoseOnCountess__FP4MobyT0 -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the Countess's rose attached to her bone, moves it to her other hand
 * during the first animation and gives it to the player when one ends.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;    /* 0x00 */
    VEC4 forward;  /* 0x10 */
    VEC4 up;       /* 0x20 */
    VEC4 pos;      /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct RoseParams {
    Moby *holder;             /* 0x00 */
} RoseParams;

typedef struct RoseState {
    int type;                 /* 0x00 */
    int unk_04;               /* 0x04 */
    MATRIX4 offset;           /* 0x08 */
    unsigned char bone;       /* 0x48 */
    unsigned char unk_49;     /* 0x49 */
} RoseState;

struct Moby {
    MATRIX4 matrix;           /* 0x00 */
    char pad_40[5];
    unsigned char mode;       /* 0x45 */
    char pad_46[0xE];
    RoseParams *params;       /* 0x54 */
    RoseState *state;         /* 0x58 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;               /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

void DanceRose_CountessRoseOnCountess__FP4MobyT0(Moby *countess, Moby *rose)
{
    RoseParams *params = rose->params;
    RoseState *state = rose->state;
    int anim = MOBY_GetMobyAnim__FPC4Moby(countess);
    MATRIX4 mtx;

    if (anim == 0x19) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(countess);

        if (time >= 0.733333349f) {
            params->holder = g_pActivePlayer->moby;
            state->bone = 0x19;
            rose->mode = 0;
            return;
        }
        if (time >= 0.366666675f && state->bone != 0x1A) {
            MATRIX4 world;

            state->bone = 0x1A;
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(countess, &world, 0x1A, 1, 0);
            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&mtx, &world);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->offset, &rose->matrix, &mtx);
        }
    } else if (anim == 0x1A) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(countess) >= 2.0333333f) {
            params->holder = g_pActivePlayer->moby;
            rose->mode = 2;
            state->bone = 0xC;
        }
    }
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(countess, &mtx, state->bone, 1, 0);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&rose->matrix, &state->offset, &mtx);
}
