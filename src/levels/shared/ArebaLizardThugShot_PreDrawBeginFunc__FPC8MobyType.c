/* ArebaLizardThugShot_PreDrawBeginFunc__FPC8MobyType -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every active shot of the arena lizard thug as a bright core and three
 * trailing cards of flickering colour, and lets shots in flight give off a streak
 * particle.
 * The draw objects returned by the card calls are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ShotState {
    char pad_00[0x8];
    float unk_08;               /* 0x08 */
} ShotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 axis;                  /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    ShotState *state;           /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                /* 0x00 */
    float radius0, radius1;     /* 0x0C */
    VEC3 axis;                  /* 0x14 */
    float minCosine;            /* 0x20 */
    const STREAK_Config *config; /* 0x24 */
} STREAK_ConeEmitter;

typedef struct DrawObj DrawObj;

extern const float D_L03_002D4D70[3];
extern const float D_L03_002D4D80[4];
extern const unsigned int D_L03_002D4D90[4];
extern const unsigned int D_L03_002D4DA0[4];
extern unsigned int g_aLizardThugShotCore_mat;
extern unsigned int g_aLizardThugShotBullet_mat;
extern int D_L03_00294C74;
extern STREAK_ConeEmitter D_L03_00294CA8;

extern int rand(void);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int wanted, float age, float step);

static __inline__ void VEC_MoveBack(VEC3 *out, const VEC3 *pos, const VEC3 *axis, float distance)
{
    out->x = pos->x - axis->x * distance;
    out->y = pos->y - axis->y * distance;
    out->z = pos->z - axis->z * distance;
}

static __inline__ void VEC_Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void ArebaLizardThugShot_PreDrawBeginFunc__FPC8MobyType(const MobyType *type)
{
    Moby *moby = type->mobys;
    Moby *end = moby + type->numMobys;

    for (; moby != end; moby++) {
        if (moby->flags & 1) {
            ShotState *state = moby->state;
            VEC3 pos;
            unsigned int color;

            color = COLOR_Lerp__FUiUif(D_L03_002D4D90[0], D_L03_002D4DA0[0], rand() * 4.656613e-10f);
            pos.x = moby->pos.x;
            pos.y = moby->pos.y;
            pos.z = moby->pos.z;
            {
                float size = D_L03_002D4D80[0] * 0.4f;

                DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_aLizardThugShotCore_mat, size, size, color, 0, 0.0f);
            }
            VEC_MoveBack(&pos, &moby->pos, &moby->axis, D_L03_002D4D70[0]);
            color = COLOR_Lerp__FUiUif(D_L03_002D4D90[1], D_L03_002D4DA0[1], rand() * 4.656613e-10f);
            {
                float size = D_L03_002D4D80[1] * 0.4f;

                DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_aLizardThugShotBullet_mat, size, size, color, 0, 0.0f);
            }
            VEC_MoveBack(&pos, &moby->pos, &moby->axis, D_L03_002D4D70[1]);
            color = COLOR_Lerp__FUiUif(D_L03_002D4D90[2], D_L03_002D4DA0[2], rand() * 4.656613e-10f);
            {
                float size = D_L03_002D4D80[2] * 0.4f;

                DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_aLizardThugShotBullet_mat, size, size, color, 0, 0.0f);
            }
            VEC_MoveBack(&pos, &moby->pos, &moby->axis, D_L03_002D4D70[2]);
            color = COLOR_Lerp__FUiUif(D_L03_002D4D90[3], D_L03_002D4DA0[3], rand() * 4.656613e-10f);
            {
                float size = D_L03_002D4D80[3] * 0.4f;

                DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_aLizardThugShotBullet_mat, size, size, color, 0, 0.0f);
            }

            if (state->unk_08 > 0.0f) {
                VEC_Negate(&D_L03_00294CA8.axis, &moby->axis);
                D_L03_00294CA8.center.x = moby->pos.x;
                D_L03_00294CA8.center.y = moby->pos.y;
                D_L03_00294CA8.center.z = moby->pos.z;
                EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00294C74, &D_L03_00294CA8, 1, 0.0f, 0.0f);
            }
        }
    }
}
