/* CuffLinkBomb_PostAnimCallback__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Trails sparks behind the bomb of the transformed gadget and, while the bomb
 * waits on the ground, draws its blinking light.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;                    /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    void *state;                /* 0x58 */
} Moby;

typedef struct CuffLinkBombState {
    char pad_00[0x84];
    int blinkTimer;             /* 0x84 */
} CuffLinkBombState;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                /* 0x00 */
    char pad_0C[8];
    VEC3 axis;                  /* 0x14 */
    float minCosine;            /* 0x20 */
    const void *config;         /* 0x24 */
} STREAK_ConeEmitter;

extern STREAK_ConeEmitter D_L01_0026B6D0;
extern int D_L01_0026B698;
extern unsigned int D_L01_003B1D34;

extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float age, float step);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int blend, float bias);

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CuffLinkBomb_PostAnimCallback__FP4Moby(Moby *self)
{
    VEC3 pos;

    if (GADGET_IsTransformed__FUi(12)) {
        Vec3_Copy(&D_L01_0026B6D0.axis, &self->up);
        Vec3_Copy(&D_L01_0026B6D0.center, &self->pos);
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L01_0026B698, &D_L01_0026B6D0, 3, 0.0f, 0.0f);
    }
    if (self->mode == 1) {
        CuffLinkBombState *state;

        if (MOBY_GetMobyAnimTime__FPC4Moby(self) < 1.0f / 3.0f) {
            return;
        }
        state = self->state;
        if (state->blinkTimer <= 0) {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 3, 0, 0);
            DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, D_L01_003B1D34, 0.25f, 0.25f, 0xFF0000FF, 0, 0.2f);
            DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, D_L01_003B1D34, 0.15f, 0.15f, 0x7FFFFFFF, 0, 0.2f);
        }
    }
}
