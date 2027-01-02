/* Update__7CPEnterf -- 1880 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the enemy along its entry path with a trail of particles, then makes
 * it jump out and fall onto its navigation grid, keeping its collision proxy
 * in the dynamic world grid up to date.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xB];
    unsigned char grid; /* 0x0F */
    const Moby *moby; /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct NavigateNode {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} NavigateNode;

typedef struct NavigateMap {
    char pad_00[0x58];
    NavigateNode *nodes; /* 0x58 */
} NavigateMap;

typedef struct Navigate {
    char pad_00[0x34];
    NavigateMap *map; /* 0x34 */
} Navigate;

typedef struct EnemyParams {
    Navigate navigate; /* 0x00 */
} EnemyParams;

typedef struct EnemyState {
    char pad_00[0x8];
    WorldGridTransientLink link; /* 0x08 */
    char pad_20[0xE0];
    VEC3 landing; /* 0x100 */
    int node; /* 0x10C */
} EnemyState;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;
} MobyType;

struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0xF];
    EnemyParams *params; /* 0x54 */
    EnemyState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
};

typedef struct EnterData {
    VEC3 velocity; /* 0x00 */
    float time; /* 0x0C */
    unsigned char finished; /* 0x10 */
} EnterData;

typedef struct StateOwner {
    char pad_00[0xC];
    EnterData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateOwner;

typedef struct CPEnter {
    char pad_00[0x4];
    StateOwner *owner; /* 0x04 */
} CPEnter;

typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_PointVolume {
    VEC3 point;
} GENPAR_PointVolume;

extern WorldGrid G_dynaGrid[];
extern int D_L27_0020B4B4;
extern const GENPAR_UVColorRotVelGravConfig D_L27_0020B4C0;

extern int rand(void);
extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                              int b, float start);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void
GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int pool, const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_PointVolume *volume,
    const VEC3 *velocity, int count, float time, float step);

#define GRAVITY 0.045f
#define GROUND_HEIGHT 5.0f

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * ((max - min) * 4.6566128730773926e-10f) + min;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                 unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                  max, attributes);
}

static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

/* Puts the collision proxy of a moby where the moby is now. */
static __inline__ void UpdateCollision(Moby *moby, WorldGridTransientLink *link)
{
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;
    unsigned int gridAttributes;
    unsigned int base;
    unsigned int plain;

    form = &moby->type->forms[moby->form];
    base = moby->flags & 0x1420;
    plain = base | 1;
    attributes = base | 0x81;
    if (form->field_0C == 0) {
        attributes = plain;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    gridAttributes = attributes | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->moby)) {
        AddToGrid(link, &min, &max, gridAttributes, SelectGrid(&min, &max));
    } else {
        Unlink(link);
    }
}

static __inline__ NavigateNode *GetNode(const Navigate *navigate, int index)
{
    return &navigate->map->nodes[index];
}

/* Throws one particle upwards from a point, in a random direction. */
#define EMIT_SPARK(from)                                                                          \
    {                                                                                             \
        GENPAR_PointVolume volume;                                                                \
        VEC3 velocity;                                                                            \
                                                                                                  \
        Copy3(&volume.point, (from));                                                             \
        velocity = (VEC3){RandomRange(0.0f, 1.0f), 1.0f, RandomRange(0.0f, 1.0f)};                \
        Scale(&velocity, &velocity, 0.15f);                                                       \
        GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff( \
            D_L27_0020B4B4, &D_L27_0020B4C0, &volume, &velocity, 1, 0.0f, 0.0f);                  \
    }

/* Works out the velocity of a jump that rises to a point and falls to the ground beyond it. */
static __inline__ void AimJump(VEC3 *velocity, const VEC3 *from, const VEC3 *to)
{
    VEC3 delta;
    float rise;
    float fall;
    float scale;

    Subtract(&delta, to, from);
    rise = sqrtf(2.0f * (delta.y + GROUND_HEIGHT) / GRAVITY);
    fall = sqrtf(2.0f * GROUND_HEIGHT / GRAVITY);
    scale = 1.0f / (rise + fall);
    velocity->y = rise * GRAVITY;
    velocity->x = scale * delta.x;
    velocity->z = scale * delta.z;
}

void Update__7CPEnterf(CPEnter *self, float dt)
{
    Moby *moby = self->owner->moby;
    EnterData *data = self->owner->data;
    EnemyParams *params = moby->params;
    EnemyState *state = moby->state;

    if (data->finished) {
        int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

        if (anim == 13) {
            data->velocity.y -= GRAVITY;
            Add((VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.pos, &data->velocity);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 14, 0.125f, 0, 1, 0.0f);
            }
        } else if (anim == 14) {
            data->velocity.y -= GRAVITY;
            Add((VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.pos, &data->velocity);
            if (moby->matrix.pos.y <= GROUND_HEIGHT && data->velocity.y <= 0.0f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 15, 0.125f, 0, 1, 0.0f);
                moby->matrix.pos.y = GROUND_HEIGHT;
                Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(&params->navigate, &moby->matrix.pos);
                UpdateCollision(moby, &state->link);
                GetNode(&params->navigate, state->node)->flags &= ~4;
            }
        }
    } else {
        unsigned int i;

        data->time += 1.0f / 25.0f;
        Add((VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.pos, &data->velocity);
        for (i = 0; i < 3; i++) {
            EMIT_SPARK((VEC3 *)&moby->matrix.pos);
        }
        if (data->time >= 3.5f) {
            moby->flags &= ~0x20;
            moby->matrix.pos.y = -6.5f;
            data->finished = 1;
            data->time = 0.0f;
            AimJump(&data->velocity, (VEC3 *)&moby->matrix.pos, &state->landing);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.125f, 0, 1, 0.0f);
        }
        UpdateCollision(moby, &state->link);
    }
}
