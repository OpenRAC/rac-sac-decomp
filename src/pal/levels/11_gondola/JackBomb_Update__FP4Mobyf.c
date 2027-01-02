/* JackBomb_Update__FP4Mobyf -- 1952 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one of Jack's bombs: it flies up out of sight, waits, drops on a random
 * point of the arena, bounces once, then blinks faster and faster until it
 * explodes. At the end it blinks on every picture in the European release, on every
 * second picture in the American one.
 *
 * Adapted from rac-sac-decomp src/levels/11_gondola/JackCard_Update__FP4Mobyf.c.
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

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[4];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int mobyCount;                  /* 0x3C */
    char pad_40[0xB];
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
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[8];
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

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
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
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                         const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* Refreshes the entry after a move: an owner without a collision box leaves the grid. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

typedef struct SOUND_ASSET_HANDLE {
    int id;                         /* 0x00 */
} SOUND_ASSET_HANDLE;

/* The bomb is drawn at three times its size and rests on its radius. */
#define BOMB_SCALE 3.0f
#define BOMB_REST_HEIGHT (0.14f * BOMB_SCALE)

enum {
    BOMB_RISE,
    BOMB_WAIT,
    BOMB_DROP,
    BOMB_BOUNCE,
    BOMB_FUSE
};

typedef struct BombState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 velocity;                  /* 0x18 */
    VEC3 target;                    /* 0x24 */
    char pad_30[8];
    float spin;                     /* 0x38 */
    float blinkTimer;               /* 0x3C */
    unsigned char lit;              /* 0x40 */
} BombState;

typedef struct JackPointer {
    Moby *moby;                     /* 0x00 */
} JackPointer;

extern JackPointer D_L11_00284D78;
extern SOUND_ASSET_HANDLE D_L11_003C92A8;
extern SOUND_ASSET_HANDLE D_L11_003C92B0;
extern VEC3 D_L11_002C5A18[2];
extern unsigned int D_L11_003CBF04;

extern float sqrtf(float x);
extern int rand(void);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y,
                                                              float z);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int texture,
                                                   float width, float height, unsigned int color,
                                                   int blend, float depth, int flag);
extern void JackBomb_UpdateRotation__FP4Mobyf(Moby *self, float angle);
extern void JackBomb_Explode__FP4Moby(Moby *self);
extern void JackBomb_ReticleUpdate__FP4Moby(Moby *self);
extern void JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3(Moby *jack, VEC3 *out);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Unit direction on the ground plane from one point to another. */
static __inline__ void FlatDirection(VEC3 *out, const VEC3 *to, const VEC3 *from)
{
    float inv;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    inv = 1.0f / sqrtf(out->x * out->x + out->z * out->z);
    out->x = inv * out->x;
    out->z = inv * out->z;
}

/* One red glow card at a point of the bomb. */
static __inline__ void DrawGlow(const Moby *self, const VEC3 *offset)
{
    VEC3 pos;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, offset);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, D_L11_003CBF04, 0.75f, 0.75f, 0xFFFF0055, 0, 0.4f,
                                            0);
}

void JackBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    BombState *state = self->state;

    switch (self->mode) {
    case BOMB_RISE:
        JackBomb_UpdateRotation__FP4Mobyf(self, state->spin);
        AddVec3((VEC3 *)&self->matrix.row[3], &state->velocity);
        if (self->matrix.row[3].y >= 20.0f) {
            self->mode = BOMB_WAIT;
            self->timer = 25.0f;
            self->flags |= 0x20;
            JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3(D_L11_00284D78.moby, &state->target);
        }
        break;

    case BOMB_WAIT:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = BOMB_DROP;
            self->flags &= ~0x20;
            CopyVec3((VEC3 *)&self->matrix.row[3], &state->target);
            self->matrix.row[3].y += 20.0f;
            FlatDirection((VEC3 *)&self->matrix.row[2], (VEC3 *)&self->matrix.row[3],
                          (VEC3 *)&D_L11_00284D78.moby->matrix.row[3]);
            self->matrix.row[2].y = 0.0f;
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->matrix.row[0],
                                               (VEC3 *)&self->matrix.row[1],
                                               (VEC3 *)&self->matrix.row[2]);
            JackBomb_UpdateRotation__FP4Mobyf(self, RandomRange(-3.14159265f, 3.14159265f));
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, BOMB_SCALE,
                                                          BOMB_SCALE, BOMB_SCALE);
        }
        break;

    case BOMB_DROP:
        JackBomb_UpdateRotation__FP4Mobyf(self, state->spin);
        self->matrix.row[3].y -= 30.0f * (1.0f / 25.0f);
        if (self->matrix.row[3].y <= BOMB_REST_HEIGHT) {
            self->matrix.row[3].y = BOMB_REST_HEIGHT;
            state->velocity.y = RandomRange(10.0f * (1.0f / 25.0f), 15.0f * (1.0f / 25.0f));
            self->mode = BOMB_BOUNCE;
            self->phase = 0;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C92A8, 1.0f, 1.0f,
                                                                  1, 1.0f, 0, 0);
        }
        UpdateTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
        break;

    case BOMB_BOUNCE:
        self->matrix.row[3].y += state->velocity.y;
        state->velocity.y -= 60.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        JackBomb_UpdateRotation__FP4Mobyf(self, state->spin);
        if (self->matrix.row[3].y <= BOMB_REST_HEIGHT) {
            if (self->phase == 0) {
                self->matrix.row[3].y = BOMB_REST_HEIGHT;
                state->velocity.y *= -0.4f;
                state->spin *= 0.4f;
                self->phase = 1;
            } else {
                self->matrix.row[3].y = BOMB_REST_HEIGHT;
                self->timer = RandomRange(50.0f, 250.0f);
                self->mode = BOMB_FUSE;
                state->blinkTimer = 5.0f;
                state->lit = 1;
            }
        }
        UpdateTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
        break;

    case BOMB_FUSE:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            JackBomb_Explode__FP4Moby(self);
        } else if (self->timer < 75.0f) {
            if (self->timer + 1.0f >= 75.0f)
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C92B0, 1.0f,
                                                                      1.0f, 1, 1.0f, 0, 0);
            JackBomb_ReticleUpdate__FP4Moby(self);
            if (self->timer <= 50.0f) {
                state->blinkTimer -= 1.0f;
                if (state->blinkTimer <= 0.0f) {
                    state->lit ^= 1;
                    state->blinkTimer = Lerp(0.0f, 5.0f, self->timer / 50.0f);
                }
                if (state->lit) {
                    const VEC3 *offset = D_L11_002C5A18;
                    const VEC3 *end = offset + 2;

                    do {
                        DrawGlow(self, offset);
                        offset++;
                    } while (offset < end);
                }
            }
        }
        break;
    }
}
