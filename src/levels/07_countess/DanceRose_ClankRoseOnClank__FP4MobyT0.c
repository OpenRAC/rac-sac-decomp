/* DanceRose_ClankRoseOnClank__FP4MobyT0 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps Clank's rose attached to his bone during the rose animation, moves it
 * to the other hand part way through and gives it to the Countess at the end.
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

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void DanceRose_UpdateBlink__FP4Moby(Moby *rose);
extern Moby *Countess_GetInstance__Fv(void);

void DanceRose_ClankRoseOnClank__FP4MobyT0(Moby *clank, Moby *rose)
{
    RoseParams *params = rose->params;
    RoseState *state = rose->state;
    MATRIX4 world;

    if (MOBY_GetMobyAnim__FPC4Moby(clank) == 0x69) {
        float time;

        DanceRose_UpdateBlink__FP4Moby(rose);
        time = MOBY_GetMobyAnimTime__FPC4Moby(clank);
        if (time >= 2.0333333f) {
            params->holder = Countess_GetInstance__Fv();
            rose->mode = 1;
            state->bone = 0xFF;
            return;
        }
        if (time >= 1.63333333f && state->bone != 0x2C) {
            MATRIX4 inverse;

            state->bone = 0x2C;
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(clank, &world, 0x2C, 1, 0);
            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &world);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->offset, &rose->matrix, &inverse);
        }
    }
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(clank, &world, state->bone, 1, 0);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&rose->matrix, &state->offset, &world);
}
