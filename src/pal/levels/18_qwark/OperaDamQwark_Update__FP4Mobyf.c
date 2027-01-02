/* OperaDamQwark_Update__FP4Mobyf -- 1628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the dam Qwark of the leak verse: aims its spotlight cone, fades the leaks
 * out when the dam broke, raises or lowers the progress, swings the figure on its
 * spring, moves it with the progress and refreshes its collision and target entries.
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

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;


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
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct TieInstance {
    char pad_00[0xA0];
    unsigned long long flags : 41;  /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long rest : 15;
} TieInstance;

typedef struct Tie {
    char pad_00[0x48];
    TieInstance *instance;          /* 0x48 */
} Tie;

#define NUM_LEAKS 3

typedef struct DamQwarkParams {
    char pad_00[4];
    Tie *leaks[NUM_LEAKS];          /* 0x04 */
} DamQwarkParams;

struct Spotlight;

typedef struct SpotlightParams {
    char pad_00[0xC];
    unsigned int color;             /* 0x0C */
} SpotlightParams;

/* The matrix that steps the angle and the speed of a damped swing by one frame. */
typedef struct SwingStep {
    float angleFromAngle;           /* 0x00 */
    float angleFromSpeed;           /* 0x04 */
    float speedFromAngle;           /* 0x08 */
    float speedFromSpeed;           /* 0x0C */
} SwingStep;

typedef struct DamQwarkState {
    WorldGridTransientLink link;    /* 0x00 */
    struct Spotlight *spotlight;    /* 0x18 */
    float progress;                 /* 0x1C */
    float angle;                    /* 0x20 */
    SwingStep step;                 /* 0x24 */
    float speed;                    /* 0x34 */
    unsigned int target;            /* 0x38 */
} DamQwarkState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    DamQwarkParams *params;         /* 0x54 */
    DamQwarkState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

#define BOSS_BAR_NAME 0x7C7
#define CONE_TANGENT 0.267807305f

extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_DownVector;
extern const SpotlightParams D_L18_00214218;
extern WorldGrid G_dynaGrid[];
extern float fabsf(float x);
extern float sqrtf(float x);
extern struct Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *matrix, const SpotlightParams *params);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(struct Spotlight *light, const MATRIX43 *matrix);
extern float Spotlight_GetLength__FP9Spotlight(struct Spotlight *light);
extern const SpotlightParams *Spotlight_GetParams__FP9Spotlight(struct Spotlight *light);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
struct DrawObj;
extern struct DrawObj *DRAW_DrawCone__FifPC8MATRIX43UiUifb(int segments, float radius, const MATRIX43 *matrix, unsigned int color,
                                               unsigned int material, float length, int capped);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(
    int segments, float radius, const MATRIX43 *matrix, unsigned int color, unsigned int material, float length,
    int capped, int visible, int blend);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(VEC4 *out, const VEC3 *base, float angle);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(unsigned int id, const MATRIX4 *matrix);
extern void ENEMYTARGET_SetTargetPos__FUiPC4VEC3(unsigned int id, const VEC4 *pos);
extern void ENEMYTARGET_SetTargetMoby__FUiP4Moby(unsigned int id, Moby *moby);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void SetAlpha(Tie *tie, unsigned char alpha)
{
    if (tie != 0 && tie->instance != 0)
        tie->instance->alpha = alpha;
}

static __inline__ void StepSwing(const SwingStep *step, float *angle, float *speed)
{
    float newAngle = step->angleFromAngle * *angle + step->angleFromSpeed * *speed;
    float newSpeed = step->speedFromAngle * *angle + step->speedFromSpeed * *speed;

    *speed = newSpeed;
    *angle = newAngle;
}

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

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                       unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void MoveTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        Unlink(link);
}

void OperaDamQwark_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    DamQwarkState *state = self->state;
    DamQwarkParams *params = self->params;
    MATRIX43 matrix;

    CopyVector(&matrix.row[2], &G_DownVector);
    CopyVector(&matrix.row[1], &G_AtVector);
    CopyVector(&matrix.row[0], &G_LeftVector);
    matrix.pos.x = self->matrix.pos.x;
    matrix.pos.z = self->matrix.pos.z;
    matrix.pos.y = 15.0f;
    if (state->spotlight == 0) {
        state->spotlight = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&matrix, &D_L18_00214218);
    } else {
        unsigned int material;
        unsigned int color;
        float length;
        float radius;

        Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->spotlight, &matrix);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0, -1, 0, 0, 0, 0, 0, 3, 0, 0);
        length = Spotlight_GetLength__FP9Spotlight(state->spotlight);
        radius = length * CONE_TANGENT;
        color = (Spotlight_GetParams__FP9Spotlight(state->spotlight)->color & 0xFFFFFF) | 0x20000000;
        if (DRAW_DrawCone__FifPC8MATRIX43UiUifb(16, radius, &matrix, color, material, length, 0))
            SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, radius, &matrix, 0x3FFFFFFF, material,
                                                                             length, 0, 0, 1);
    }
    if (self->mode == 2) {
        unsigned int i;
        int alpha;

        self->timer += 1.0f / 50.0f;
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        alpha = (int)(self->timer * -255.0f) + 255;
        for (i = 0; i < NUM_LEAKS; i++)
            SetAlpha(params->leaks[i], alpha);
        return;
    }
    if (self->mode == 0) {
        state->progress += 0.02f * (1.0f / 25.0f);
        if (state->progress >= 1.0f) {
            unsigned int i;

            for (i = 0; i < NUM_LEAKS; i++)
                TIE_DisableCollision__FP3Tie(params->leaks[i]);
            self->mode = 2;
            self->timer = 0.0f;
            state->progress = 1.0f;
        }
    } else if (self->mode == 1) {
        state->progress -= 0.05f * (1.0f / 25.0f);
        if (state->progress < 0.0f)
            state->progress = 0.0f;
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.0f)
            self->mode = 0;
    }
    if (fabsf(state->angle) > 0.0f) {
        StepSwing(&state->step, &state->angle, &state->speed);
        VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(&self->matrix.forward, &G_LeftVector, state->angle);
        Cross(&self->matrix.up, &self->matrix.forward, &self->matrix.right);
        Normalize(&self->matrix.up);
    }
    HUDBOSSBAR_Refresh__FUiffUc(BOSS_BAR_NAME, 1.0f, state->progress, 75);
    self->matrix.pos.x = Lerp(LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.x, 46.0f, state->progress);
    MoveTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
    ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(state->target, &self->matrix);
    ENEMYTARGET_SetTargetPos__FUiPC4VEC3(state->target, &self->matrix.pos);
    ENEMYTARGET_SetTargetMoby__FUiP4Moby(state->target, self);
}
