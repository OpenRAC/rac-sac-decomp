/* Acidbomb_HandleDamage__FP4Mobyf -- 748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every object touched by the acid. While the bomb is in its first
 * mode each hit also throws a spinner particle from the object.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyForm {
    char pad_00[0x2C];
    float radius;                   /* 0x2C */
    char pad_30[0x04];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x04];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x18];
    void *damageHandler;            /* 0x20 */
} MobyType;

typedef struct AcidbombState {
    struct Moby *owner;             /* 0x00 */
} AcidbombState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AcidbombState *state;           /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

#define PI 3.1415927f

extern PLAYER *g_pActivePlayer;
extern unsigned int D_L30_0025CC80;     /* spinner particle system */
extern VEC3 D_L30_002A8D78;             /* spinner velocity */

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos,
    float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void MootatorSpinner_EmitParticle__FUiP4VEC3T1ffffUiff(unsigned int system, VEC3 *pos, VEC3 *velocity,
    float size, float x1, float x2, float x3, unsigned int color, float life, float x5);
extern void FinalBossFightController_DamageClankVOUpdate__Fv(void);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int attack, unsigned int source,
    VEC3 *direction, VEC3 *pos, Moby *attacker);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomUnit();
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

/* The radius of the current form, at least 0.5; the limit is passed by reference. */
static __inline__ float GetRadius(Moby *moby)
{
    float least;

    return *Max(&moby->type->forms[moby->form].radius, (least = 0.5f, &least));
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Acidbomb_HandleDamage__FP4Mobyf(Moby *self, float range)
{
    Moby *hits[32];
    VEC3 *center = &self->pos;
    Moby *owner = self->state->owner;
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 32, center, range,
        0x929, 0x101, 0x3B, 1);
    int i;

    if (count != 0) {
        for (i = 0; i < count; i++) {
            Moby *hit = hits[i];
            VEC3 *hitPos = &hit->pos;
            VEC3 direction;

            if (owner != hit) {
                Subtract(&direction, hitPos, center);
                if (hit->type->damageHandler != 0) {
                    if (self->mode == 1) {
                        float angle = RandomUnit() * 2.0f * PI;
                        VEC3 side;
                        VEC3 pos;
                        float radius;
                        float distance;
                        float speed;

                        side.x = cosf(angle);
                        side.z = sinf(angle);
                        side.y = 0.2f;
                        radius = GetRadius(hit);
                        distance = RandomRange(radius * 0.5f, radius);
                        pos.x = hitPos->x + side.x * distance;
                        pos.y = hitPos->y + side.y * distance;
                        pos.z = hitPos->z + side.z * distance;
                        speed = RandomRange(0.05f, 0.2f);
                        MootatorSpinner_EmitParticle__FUiP4VEC3T1ffffUiff(D_L30_0025CC80, &pos, &D_L30_002A8D78, 0.01f,
                            speed, 0.2f, 15.0f, 0xFF40FF80, 5.0f, 0.0f);
                    }
                    if (hit == g_pActivePlayer->moby) {
                        FinalBossFightController_DamageClankVOUpdate__Fv();
                    }
                    ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(hit, 0x8FC03FBE, 0xE70C9C6C, &direction, center, self);
                }
            }
        }
    }
}
