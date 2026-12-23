/* Lvl04Gondola_Init__FP4Moby -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a gondola up: clears its movement, starts its two sounds, enters it in the
 * dynamic world grid and resets the jet effects of its seven engines.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct JET_Effect {
    char pad_00[0x68];
} JET_Effect;

typedef struct JET_EffectConfig {
    char pad_00[0x1A0];
} JET_EffectConfig;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct GondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    char pad_20[4];
    int unk_24;                     /* 0x24 */
    float topSpeed;                 /* 0x28 */
    float speed;                    /* 0x2C */
    float targetSpeed;              /* 0x30 */
    float unk_34;                   /* 0x34 */
    char pad_38[4];
    VEC3 unk_3C;                    /* 0x3C */
    float unk_48;                   /* 0x48 */
    float unk_4C;                   /* 0x4C */
    unsigned char inGrid;           /* 0x50 */
    unsigned char enginesOn;        /* 0x51 */
    unsigned char unk_52;           /* 0x52 */
    unsigned char unk_53;           /* 0x53 */
    unsigned char unk_54;           /* 0x54 */
    unsigned char unk_55;           /* 0x55 */
    char pad_56[2];
    int engineSound;                /* 0x58 */
    int moveSound;                  /* 0x5C */
    JET_Effect engines[7];          /* 0x60 */
} GondolaState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const VEC3 D_L10_002AEE68[7];
extern const int D_L10_002AEEC0[7];
extern JET_EffectConfig D_L10_003B2578[];
extern SoundHandle D_L10_003B2A58[];

extern int MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(Moby *moby,
    const SoundHandle *sound, const VEC3 *offset, float volume, float pitch, int loop,
    float distance, int flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SoundHandle *sound, float volume, float pitch, int loop, float distance,
    unsigned char group, int flag);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(JET_Effect *effect,
    const JET_EffectConfig *config, const VEC3 *pos, const VEC3 *dir);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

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

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                 const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link,
        min, max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Clear2(float *v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
}

static __inline__ void Clear3(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

int Lvl04Gondola_Init__FP4Moby(Moby *self)
{
    GondolaState *state = self->state;
    unsigned int i;

    state->inGrid = 1;
    state->topSpeed = 0.0f;
    state->speed = 0.0f;
    state->unk_1C = 0;
    state->unk_24 = 0;
    state->unk_55 = 0;
    state->unk_52 = 0;
    state->unk_53 = 0;
    state->enginesOn = 1;
    state->unk_54 = 0;
    state->unk_18 = 0;
    state->unk_34 = 1.0f;
    self->mode = 1;

    state->engineSound = MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(self,
        &D_L10_003B2A58[2], &D_L10_002AEE68[3], 1.0f, 1.0f, 1, 1.0f, 0);
    state->moveSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
        &D_L10_003B2A58[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));

    for (i = 0; i < 7; i++) {
        VEC3 pos;
        VEC3 dir;

        Negate(&dir, (const VEC3 *)&self->matrix.row[2]);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L10_002AEE68[i]);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(&state->engines[i],
            &D_L10_003B2578[D_L10_002AEEC0[i]], &pos, &dir);
    }

    Clear2(&state->unk_48);
    Clear3(&state->unk_3C);
    return 1;
}
