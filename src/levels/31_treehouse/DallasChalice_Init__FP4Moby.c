/* DallasChalice_Init__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the chalice unless its flag is already set: its flares, the turn it makes
 * every frame, and its size, which is twice that of the model.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DallasChaliceState {
    char flares[0x30];              /* 0x00 */
    float spinSin;                  /* 0x30 */
    float spinCos;                  /* 0x34 */
} DallasChaliceState;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    char pad_2C[0x2C];
    DallasChaliceState *state;      /* 0x58 */
} Moby;

extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern char D_L31_00388FB0[];
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *cluster, const void *config, int count);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMatrix(Moby *moby, float scale)
{
    Scale(&moby->right, scale);
    Scale(&moby->up, scale);
    Scale(&moby->forward, scale);
}

int DallasChalice_Init__FP4Moby(Moby *self)
{
    DallasChaliceState *state = self->state;
    float cosine;

    if (GLOBAL_GetFlag__FUiUc(0xCB, 0xFF)) {
        return -1;
    }
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(state->flares, D_L31_00388FB0, 2);
    cosine = cosf(0.05f);
    state->spinSin = sqrtf(1.0f - cosine * cosine);
    state->spinCos = cosine;
    ScaleMatrix(self, 2.0f);
    return 1;
}
