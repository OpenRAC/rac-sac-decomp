/* PostAnimCallback__21HoloMonocleMarkEffectP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the mark to its bone on the target, a little above it, and draws the
 * mark's card there. The card that the drawing call returns is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MonocleEnemyInfo {
    char pad_00[0x30];
    unsigned int aimBone;           /* 0x30 */
} MonocleEnemyInfo;

typedef struct MarkState {
    char pad_00[0x10];
    const MonocleEnemyInfo *info;   /* 0x10 */
} MarkState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    MarkState *state;               /* 0x58 */
} Moby;

typedef struct HoloMonocleMarkEffect {
    char pad_00[0xC];
    Moby *owner;                    /* 0x0C */
} HoloMonocleMarkEffect;

typedef struct MaterialRef {
    unsigned int id;                /* 0x00 */
} MaterialRef;

extern MaterialRef g_holoMonocleMark_material;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC4 *pos, const VEC4 *normal, unsigned int material, float width, float height, unsigned int color);

static __inline__ void SetPosition(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* out += v * scale */
static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void PostAnimCallback__21HoloMonocleMarkEffectP4Moby(HoloMonocleMarkEffect *self, Moby *moby)
{
    VEC3 pos;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, self->owner->state->info->aimBone, 1, 0);
    SetPosition(&self->owner->pos, &pos);
    AddScaled(&self->owner->pos, &self->owner->up, 0.65f);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&self->owner->pos, &self->owner->forward, g_holoMonocleMark_material.id, 0.9f, 0.9f, 0xFFFF4455);
}
