/* Update__21CasinoTouristHystericf -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a new random direction every two seconds or when the last navigation
 * step returned 0, and turns the tourist on the spot when it returned 2.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x30];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    int *navigateResult;                    /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristHysteric {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x18];
    float lastTurnTime;                     /* 0x20 */
} CasinoTouristHysteric;

extern void RunRandomly__21CasinoTouristHysteric(CasinoTouristHysteric *self);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void Update__20BasicNavigateToPointf(void *self, float dt);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Update__21CasinoTouristHystericf(CasinoTouristHysteric *self, float dt)
{
    int *navigateResult = self->machine->navigateResult;
    Moby *moby = self->machine->moby;

    if (*navigateResult == 0 || self->lastTurnTime - moby->timer > 2.0f) {
        RunRandomly__21CasinoTouristHysteric(self);
        self->lastTurnTime = moby->timer;
    } else if (*navigateResult == 2) {
        VEC4 pos;

        CopyVec4(&pos, &moby->matrix.pos);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(&moby->matrix, 0.1f);
        CopyVec4(&moby->matrix.pos, &pos);
    }
    Update__20BasicNavigateToPointf(self, dt);
}
