/* Lvl04PistonBoss_CheckForBlossom__FP4Moby -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an open blossom inside the trigger of the boss; when there is one the boss
 * is tangled in a growth, and the function returns 1.
 * The trigger is tested for null again for every blossom, as the retail code does.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct PistonBossParams *params; /* 0x54 */
    struct PistonBossState *state;  /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

typedef struct PistonBossParams {
    char pad_00[0x20];
    Moby *grunt;                    /* 0x20 */
    char pad_24[0x18];
    const void *blossomTrigger;     /* 0x3C */
    Moby *field_40;                 /* 0x40 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0xC];
    unsigned short collisionAttributes; /* 0x0C */
    char pad_0E[0xE2];
    int field_F0;                   /* 0xF0 */
} PistonBossState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value[2];
} SOUND_ASSET_HANDLE;

struct TangleGrowthConfig;

extern Moby *D_L11_00285324;
extern Moby *D_L11_00285328;
extern SOUND_ASSET_HANDLE D_L11_003CA658;
extern const struct TangleGrowthConfig D_L11_00285360;

extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void Lvl04PistonGrunt_Tangle__FP4Moby(Moby *grunt);
extern void TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(MATRIX4 *matrix, const struct TangleGrowthConfig *config);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds the rows of a matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

int Lvl04PistonBoss_CheckForBlossom__FP4Moby(Moby *self)
{
    PistonBossParams *params = self->params;
    PistonBossState *state = self->state;
    Moby *moby;

    if (params->blossomTrigger != 0) {
        for (moby = D_L11_00285324; moby != D_L11_00285328; moby++) {
            if (moby->flags & 1) {
                int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

                if ((anim == 1 || anim == 2) && params->blossomTrigger != 0
                    && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->blossomTrigger, &moby->matrix.pos)) {
                    MATRIX4 matrix;

                    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 1);
                    if (params->grunt != 0)
                        Lvl04PistonGrunt_Tangle__FP4Moby(params->grunt);
                    self->mode = 8;
                    state->field_F0 = 0;
                    state->collisionAttributes = GetCollisionAttributes(self);
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA658, 1.0f, 1.0f, 1,
                                                                          1.0f, 0, 0);
                    BuildBasis(&matrix, &self->matrix.right, &self->matrix.forward);
                    Copy4(&matrix.pos, &self->matrix.pos);
                    TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(&matrix, &D_L11_00285360);
                    if (params->field_40 != 0)
                        params->field_40->flags |= 0x10;
                    return 1;
                }
            }
        }
    }
    return 0;
}
