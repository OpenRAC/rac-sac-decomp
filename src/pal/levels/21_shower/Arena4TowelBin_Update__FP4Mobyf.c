/* Arena4TowelBin_Update__FP4Mobyf -- 968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a towel bin: a player standing on it gets a towel, is pulled into the bin,
 * rises out of it again, and then the bin rests for five seconds.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char category;                 /* 0x4B */
} MobyType;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct TowelBinState {
    WorldGridTransientLink link;            /* 0x00 */
    float exitHeight;                       /* 0x18 */
    float rise;                             /* 0x1C */
} TowelBinState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    TowelBinState *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x850];
    short field_AB4;                        /* 0xAB4 */
    short field_AB6;                        /* 0xAB6 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                         /* 0x00 */
} ActivePlayer;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern ActivePlayer g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern Moby *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(const VEC4 *position, float height, int mask, int arg3, int arg4, int category);
extern int Arena4_EnemyIsToweled__FP4Moby(Moby *moby);
extern void Arena4_EnemyAddTowel__FP4Moby(Moby *moby);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);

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

static __inline__ int IsLarge(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GetAttributes(const Moby *self)
{
    const MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1 | (form->field_0C != 0 ? 0x80 : 0);

    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

/* The last component takes the z of the second vector. */
static __inline__ void Blend(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = a->x * (1.0f - t) + b->x * t;
    out->y = a->y * (1.0f - t) + b->y * t;
    out->z = a->z * (1.0f - t) + b->z * t;
    out->w = a->w * (1.0f - t) + b->z * t;
}

static __inline__ void CopyVec(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void Arena4TowelBin_Update__FP4Mobyf(Moby *self, float dt)
{
    TowelBinState *state = self->state;
    PLAYER *player = g_pActivePlayer.player;
    VEC4 pos;

    if (self->timer >= 0.0f) {
        self->timer -= dt;
    }
    switch (self->mode) {
    case 0:
        if (MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(&g_pActivePlayer.player->pos, 1.0f, 0x29, 1, 0x10, 0) == self) {
            PLAYER *visitor = g_pActivePlayer.player;

            if (!Arena4_EnemyIsToweled__FP4Moby(visitor->moby)) {
                Arena4_EnemyAddTowel__FP4Moby(visitor->moby);
                visitor->field_AB4 = 0x40;
                visitor->field_AB6 = 0x40;
                state->rise = 0.0f;
                state->exitHeight = visitor->moby->pos.y;
                Unlink(&state->link);
                self->mode = 2;
            }
        }
        break;
    case 1:
        if (self->timer <= 0.0f) {
            self->mode = 0;
        }
        break;
    case 2:
        Blend(&pos, &self->pos, &player->moby->pos, 0.2f);
        PLAYER_SetPosition__FPC4VEC3(&pos);
        if (pos.y <= self->pos.y + 0.05f) {
            self->mode = 3;
        }
        break;
    case 3:
        state->rise += 360.0f * (1.0f / 50.0f) * (1.0f / 50.0f);
        CopyVec(&pos, &g_pActivePlayer.player->pos);
        pos.y += state->rise;
        AddScaled(&pos, &g_pActivePlayer.player->moby->up, 12.0f * (1.0f / 50.0f));
        PLAYER_SetPosition__FPC4VEC3(&pos);
        if (pos.y > state->exitHeight) {
            VEC4 min;
            VEC4 max;
            unsigned int attributes;

            player->field_AB6 = 3;
            self->mode = 1;
            self->timer = 5.0f;
            attributes = GetAttributes(self) | 0x1000;
            if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, state->link.owner)) {
                AddToGrid(&state->link, &min, &max, attributes, IsLarge(&min, &max));
            }
        }
        break;
    }
}
