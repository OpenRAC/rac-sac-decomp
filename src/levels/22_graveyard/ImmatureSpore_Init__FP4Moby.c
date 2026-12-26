/* ImmatureSpore_Init__FP4Moby -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an immature spore: turns it by a random angle, starts one of its three
 * idle animations at random and installs the animation callback.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobyAnim;

typedef struct ImmatureSporeState {
    char pad_00[8];
    Moby *fake;                     /* 0x08 */
} ImmatureSporeState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[1];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    ImmatureSporeState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
};

extern int rand(void);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void ImmatureSpore_PostAnimCallback__FP4Moby(Moby *self);

static __inline__ float RandUnit(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float RandRange(float min, float max)
{
    return RandUnit() * (max - min) + min;
}

int ImmatureSpore_Init__FP4Moby(Moby *self)
{
    ImmatureSporeState *state = self->state;
    MATRIX4 rotation;
    float pick;

    self->drawDistance = 30;
    self->updateDistance = 30;
    self->flags |= 0x800000;
    state->fake = 0;
    VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, RandRange(0.0f, 6.2831855f));
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &rotation, &self->matrix);

    pick = RandUnit();
    if (pick <= 0.33f)
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    else if (pick <= 0.67f)
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
    else
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);

    self->phase = 0;
    self->anim->postAnim = ImmatureSpore_PostAnimCallback__FP4Moby;
    return 1;
}
