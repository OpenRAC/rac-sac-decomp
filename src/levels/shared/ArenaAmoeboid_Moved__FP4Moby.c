/* ArenaAmoeboid_Moved__FP4Moby -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the amoeboid on the navigation mesh after a move and links it again
 * into the dynamic world grid. The largest size also leaves acid splashes along
 * its way and smashes the small amoeboids that it touches.
 */

typedef struct {
    float x;
    float y;
    float z;
} __attribute__((aligned(16))) VEC3;

typedef struct {
    char pad_00[0xC];
    int body;                               /* 0x0C */
    int field_10;
    int field_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x28];
    unsigned int classId;                   /* 0x30 */
    char pad_34[0x17];
    unsigned char field_4B;
} MobyType;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x08 */
    char pad_20[0x7C];
    unsigned char active;                   /* 0x9C */
    char pad_9D[3];
    int size;                               /* 0xA0 */
    char pad_A4[0x338];
    float splashPos[3];                     /* 0x3DC */
} State;

typedef struct {
    char pad_00[8];
    float radius;                           /* 0x08 */
} AcidFoodSplashConfig;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    void *navigate;                         /* 0x54 */
    State *state;                           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC3 *pos, unsigned char *moved, unsigned int flags);
extern void AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(Moby *matrix, const AcidFoodSplashConfig *config);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void Arena4Sudzer_AmoeboidSMASH__FP4Moby(Moby *moby);
extern const AcidFoodSplashConfig D_L03_002D4548;

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;
    int bit;

    if (form->body == 0) {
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
    bit = (moby->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes | 0x10;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void Relink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void MoveInGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Relink(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

static __inline__ float DistanceSquared(const float *a, const float *b)
{
    VEC3 d;

    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

static __inline__ void CopyPosition(float *to, const float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

static __inline__ void SmashSmallOnes(const VEC3 *pos)
{
    Moby *found[32];
    unsigned int count;
    unsigned int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, pos, 3.5f, 0x829, 1, 0x10, 0);
    for (i = 0; i < count; i++) {
        if (found[i]->type->classId == 0x20C6DB20) {
            Arena4Sudzer_AmoeboidSMASH__FP4Moby(found[i]);
        }
    }
}

void ArenaAmoeboid_Moved__FP4Moby(Moby *self)
{
    State *state = self->state;

    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &self->pos, 0, 4);
    if (state->active != 0) {
        MoveInGrid(&state->link, GetGridAttributes(self));
    }
    if (state->size == 2) {
        if (DistanceSquared(state->splashPos, &self->pos.x) > D_L03_002D4548.radius * 11.0f) {
            AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(self, &D_L03_002D4548);
            CopyPosition(state->splashPos, &self->pos.x);
        }
        SmashSmallOnes(&self->pos);
    }
}
