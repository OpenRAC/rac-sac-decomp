/* ThrowTieTether_Update__FP4Mobyf -- 2180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a tether: links it into the collision grid and builds its cords, then
 * spins it with a pulsing icon and an occasional flash, and once it is broken
 * lets the loose ends run back to their anchors before removing it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC3 pos;     /* 0x30 */
    float posW;
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;     /* 0x00 */
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct TetherParams *params; /* 0x54 */
    struct TetherState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
    char pad_68[8];
    float timer; /* 0x70 */
} Moby;

typedef struct TetherParams {
    Moby *anchors[3]; /* 0x00 */
} TetherParams;

typedef struct WorldGridIntersectResult {
    char pad_00[3];
    unsigned char grid; /* 0x03 */
    Moby *moby;         /* 0x04 */
} WorldGridIntersectResult;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct TetherState {
    WorldGridIntersectResult link; /* 0x000 */
    Line_Group lines[3][2];        /* 0x008 */
    char pad_248[0x30];
    unsigned char active[3];   /* 0x278 */
    VEC3 ends[3];              /* 0x27C, loose ends of the strands */
    float nextFlash;           /* 0x2A0 */
    unsigned char strandCount; /* 0x2A4 */
} TetherState;

typedef struct PLAYER {
    char pad_000[0x344];
    int unk_344; /* 0x344 */
} PLAYER;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct FlashParticle {
    float scale;        /* 0x00 */
    VEC3 pos;           /* 0x04 */
    const void *config; /* 0x10 */
} FlashParticle;

extern struct { unsigned int material; } g_throwTieTether_throwTieIcon;
extern const char g_throwTieTether_flashConfig[];
extern WorldGrid G_dynaGrid[];
extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern int D_L01_0026CB34;                    /* flash particle system */
extern unsigned int D_L01_003B0E38[2];        /* glow materials */
extern const unsigned int D_L01_002AE4E8[2];  /* glow colours */
extern const float D_L01_002AE4D8[2];         /* glow sizes */

extern int rand(void);
extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void ThrowTieTether_InitCords__FP4Moby(Moby *self);
extern void ThrowTieTether_DrawSparks__FP4Moby(Moby *self);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *position, unsigned int material, float width, float height, unsigned int color, int layer, float angle, int flag);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Returns whether the vector was long enough to be normalized. */
static __inline__ unsigned char TryNormalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

/* Makes the axes of a matrix perpendicular again, keeping up. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->up);
    Cross(&m->right, &m->forward, &m->up);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->forward, &m->up, &m->right);
    m->forward.w = 0.0f;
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

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);

    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

/* Links the tether into the near or the far collision grid. */
static __inline__ void LinkToGrid(Moby *self, WorldGridIntersectResult *link)
{
    VEC3 min;
    VEC3 max;
    unsigned int attributes = GetGridAttributes(self) | 0x10;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->moby)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

/* Rises from 0 to 1 and falls back while t goes from 0 to 1. */
static __inline__ float Triangle(float t)
{
    if (t < 0.5f) {
        t = t * 2.0f;
    } else {
        t = 1.0f - (t - 0.5f) * 2.0f;
    }
    return t;
}

static __inline__ void EmitFlash(const VEC3 *pos, float scale, const void *config)
{
    int count;
    FlashParticle *flash = PAR_Emit__FPiii(&count, D_L01_0026CB34, 1);

    if (count != 0) {
        flash->scale = scale;
        flash->pos = *pos;
        flash->config = config;
    }
}

/* Turns the tether about its forward axis without moving it. */
static __inline__ void Spin(MATRIX4 *m, float angle)
{
    VEC3 pos;

    Copy(&pos, &m->pos);
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(m, m->forward.x, m->forward.y, m->forward.z, angle);
    Orthonormalize(m);
    Copy(&m->pos, &pos);
}

static __inline__ float RandomRange(float base, float range)
{
    return rand() * 4.65661287e-10f * range + base;
}

void ThrowTieTether_Update__FP4Mobyf(Moby *self, float dt)
{
    TetherParams *params = self->params;
    TetherState *state = self->state;

    switch (self->mode) {
    case 0:
        g_throwTieTether_throwTieIcon.material = DRAW_SetMaterialTexHandle__FUii(g_throwTieTether_throwTieIcon.material, 75);
        LinkToGrid(self, &state->link);
        ThrowTieTether_InitCords__FP4Moby(self);
        self->mode = 1;
    case 1: {
        PLAYER *player;

        ThrowTieTether_DrawSparks__FP4Moby(self);
        player = g_pActivePlayer;
        if (GU_IsOnScreen__FPC4VEC3(&self->matrix.pos)) {
            int playerMode = player->unk_344;

            self->timer += 0.01f;
            if (self->timer > 1.0f) {
                self->timer = 0.0f;
            }
            {
                VEC3 point;
                unsigned int color = COLOR_Lerp__FUiUif(0x66FFFFFF, 0xFFFFFFFF, Triangle(self->timer));

                Copy(&point, &self->matrix.pos);
                point.y += 0.0f;
                DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&point, g_throwTieTether_throwTieIcon.material, 0.45f, 0.45f, color, 0, 0.0f, 1);
            }
            if (playerMode == self->mode && g_frameCount >= state->nextFlash) {
                EmitFlash(&self->matrix.pos, 1.0f, g_throwTieTether_flashConfig);
                state->nextFlash = g_frameCount + RandomRange(8.0f, 10.0f);
            }
        }
        Spin(&self->matrix, 0.05f);
        break;
    }
    case 2: {
        unsigned int stopped = 0;
        unsigned int i;

        for (i = 0; i < state->strandCount; i++) {
            if (state->active[i]) {
                VEC3 dir;
                VEC3 rest;

                Subtract(&dir, &state->ends[i], &params->anchors[i]->matrix.pos);
                if (!TryNormalize(&dir)) {
                    Line_Stop__FP10Line_Group(&state->lines[i][0]);
                    Line_Stop__FP10Line_Group(&state->lines[i][1]);
                    state->active[i] = 0;
                    stopped++;
                } else {
                    AddScaled(&state->ends[i], &dir, -0.5f);
                    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&state->ends[i], D_L01_003B0E38[1], D_L01_002AE4D8[1],
                                                            D_L01_002AE4D8[1], D_L01_002AE4E8[1], 10, 0.0f, 0);
                    Subtract(&rest, &state->ends[i], &params->anchors[i]->matrix.pos);
                    if (Dot(&dir, &rest) <= 0.0f) {
                        Line_Stop__FP10Line_Group(&state->lines[i][0]);
                        Line_Stop__FP10Line_Group(&state->lines[i][1]);
                        state->active[i] = 0;
                        stopped++;
                    }
                }
            } else {
                stopped++;
            }
        }
        if (stopped == state->strandCount) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
    }
}
