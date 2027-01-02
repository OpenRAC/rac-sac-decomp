/* KudzuJumpPad_Update__FP4Mobyf -- 2484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a kudzu jump pad: dips under the player standing on it, springs back and throws
 * him to the target, or, while growing, swells the stem and the pad to full size.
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
    unsigned int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A static object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* A reference to another moby. */
typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct KudzuJumpPadParams {
    MobyLink target;                /* 0x00 */
    float jumpHeight;               /* 0x04 */
    MobyLink base;                  /* 0x08 */
} KudzuJumpPadParams;

typedef struct KudzuJumpPadState {
    WorldGridIntersectResult link;  /* 0x00 */
    float baseScale;                /* 0x08 */
    float scale;                    /* 0x0C */
} KudzuJumpPadState;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_40[0x1EC];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x34];
    unsigned int contactFlags;      /* 0x264 */
} PLAYER;

#define MODE_IDLE 0
#define MODE_SPRINGING 1
#define MODE_GROWING 3

#define CONTACT_GROUND 2

extern PLAYER *g_pActivePlayer;
extern float g_qwark_jump_gravity;
extern WorldGrid G_dynaGrid[];
extern float sqrtf(float x);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void QWARK_Launch__FP5QWARKPC4VEC3T1(PLAYER *qwark, const VEC3 *velocity, const VEC3 *direction);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void RemoveLink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void ReinsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    RemoveLink(&G_dynaGrid[link->grid], link);
    InsertLink(link, min, max, attributes, grid);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Same after a move: an owner without a collision box leaves the grid. */
static __inline__ void UpdateLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveLink(&G_dynaGrid[link->grid], link);
}

static __inline__ void ScaleRow(VEC4 *row, float scale)
{
    row->x *= scale;
    row->y *= scale;
    row->z *= scale;
}

static __inline__ void ScaleMoby(Moby *moby, float scale)
{
    ScaleRow(&moby->matrix.row[0], scale);
    ScaleRow(&moby->matrix.row[1], scale);
    ScaleRow(&moby->matrix.row[2], scale);
}

/* Brings a moby from its current scale to another one. */
static __inline__ void SetScale(Moby *moby, float *current, float scale)
{
    ScaleMoby(moby, scale / *current);
    *current = scale;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->timer = 0.0f;
    self->phase = 0;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float FallTime(float height, float gravity)
{
    return sqrtf(2.0f * height / gravity);
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char HasReached(const float *timer, float end)
{
    unsigned char done = NearlyEqual(*timer, end);

    if (done)
        return 1;
    return 0;
}

#define SMOOTH_STEP(from, to, t) \
    ((t) <= 0.0001f ? (from) \
     : (t) >= 0.999f ? (to) \
     : ((to) - (from)) * ((t) * (t) * -2.0f * (t) + (t) * (t) * 3.0f) + (from))

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

/* Lets the pad sink; true once it is at its lowest point. */
static __inline__ unsigned char SinkPad(float *height, float top, float bottom, float *timer)
{
    AdvanceTimer(timer, 1.0f / (0.2f * 25.0f));
    *height = SMOOTH_STEP(top, bottom, *timer);
    return HasReached(timer, 1.0f);
}

/* Lets the pad spring back; true once it is at rest again. */
static __inline__ unsigned char RaisePad(float *height, float top, float bottom, float *timer)
{
    *timer -= 1.0f / (0.05f * 25.0f);
    if (*timer < 0.0f)
        *timer = 0.0f;
    *height = SMOOTH_STEP(top, bottom, *timer);
    return HasReached(timer, 0.0f);
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

void KudzuJumpPad_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    KudzuJumpPadParams *params = self->params;
    KudzuJumpPadState *state = self->state;

    if (self->mode == MODE_IDLE) {
        if ((player->contactFlags & CONTACT_GROUND) && player->ground == self)
            SetMode(self, MODE_SPRINGING);
    } else if (self->mode == MODE_SPRINGING) {
        const MATRIX4 *rest = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);

        if (self->phase == 0) {
            if (SinkPad(&self->matrix.row[3].y, rest->row[3].y, rest->row[3].y - 1.0f, &self->timer))
                self->phase = 1;
        }
        if (self->phase == 1) {
            if (RaisePad(&self->matrix.row[3].y, rest->row[3].y, rest->row[3].y - 1.0f, &self->timer)) {
                VEC3 velocity;
                VEC3 delta;
                float gravity;
                float riseTime;
                float fallTime;
                float rate;

                Sub(&delta, (VEC3 *)&params->target.moby->matrix.row[3], (VEC3 *)&player->matrix.row[3]);
                gravity = g_qwark_jump_gravity;
                riseTime = FallTime(delta.y + params->jumpHeight, gravity);
                fallTime = FallTime(params->jumpHeight, gravity);
                velocity.y = gravity * riseTime;
                rate = 1.0f / (riseTime + fallTime);
                velocity.x = rate * delta.x;
                velocity.z = rate * delta.z;
                QWARK_Launch__FP5QWARKPC4VEC3T1(player, &velocity, 0);
                self->mode = MODE_IDLE;
            }
        }
        UpdateLink(&state->link, GetCollisionAttributes(self));
    } else if (self->mode == MODE_GROWING) {
        if (self->phase == 0) {
            AdvanceTimer(&self->timer, 1.0f / (0.2f * 25.0f));
            SetScale(params->base.moby, &state->baseScale, Lerp(0.2f, 1.0f, self->timer));
            SetScale(self, &state->scale, Lerp(0.1f, 1.0f, self->timer));
            if (self->timer >= 1.0f) {
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            AdvanceTimer(&self->timer, 1.0f / (0.1f * 25.0f));
            SetScale(self, &state->scale, Lerp(1.0f, 1.1f, self->timer));
            if (self->timer >= 1.0f) {
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            AdvanceTimer(&self->timer, 1.0f / (0.1f * 25.0f));
            SetScale(self, &state->scale, Lerp(1.1f, 1.0f, self->timer));
            if (self->timer >= 1.0f) {
                AddLink(&state->link, GetCollisionAttributes(self));
                self->mode = MODE_IDLE;
            }
        }
    }
}
