/* Ratchet_UpdateFootsteps__FP4MobyP13GDE_AnimEvent -- 984 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a footstep of Ratchet: finds the ground under the foot, plays the step on that
 * surface, and leaves a footprint when he holds the shock rocket with its mod installed.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;
typedef struct GDE_AnimEvent GDE_AnimEvent;
typedef struct FootstepSounds FootstepSounds;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct MobyHandlers {
    char pad_00[0x2C];
    int (*getGround)(float *height, VEC3 *normal, CollSurfaceInfo *surface, Moby *moby); /* 0x2C */
} MobyHandlers;

typedef struct MobyModel {
    char pad_00[0x10];
    MobyHandlers *handlers;         /* 0x10 */
    char pad_14[0x1C];
    unsigned int hash;              /* 0x30 */
    char pad_34[0x17];
    unsigned char kind;             /* 0x4B */
} MobyModel;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyModel *model;               /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;             /* 0x64 */
};

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
} PLAYER;

extern PLAYER *g_pRatchetPlayer;
extern const int D_L03_002D7FB8[2];
extern FootstepSounds D_L03_003DA838;
extern int Footstep_GetType__FPC13GDE_AnimEvent(const GDE_AnimEvent *event);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, const VEC3 *direction, float length, int flags, int a, int b, unsigned int c);
extern int Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(Moby *self, const GDE_AnimEvent *event, const FootstepSounds *sounds, const CollSurfaceInfo *surface);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void ShockRocket_SpawnFootprint__FP4MobyP7MATRIX4PC15CollSurfaceInfob(Moby *weapon, MATRIX4 *matrix, const CollSurfaceInfo *surface, int left);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

/* The first six event types alternate between the two feet. */
static __inline__ int IsRightFoot(int type)
{
    return type < 6 && (type & 1) != 0;
}

static __inline__ int IsLeftFoot(int type)
{
    return type < 6 && ((type ^ 1) & 1);
}

/* The shock rocket leaves electric footprints when its mod is installed. */
static __inline__ int HasFootprintMod(const PLAYER *player)
{
    return player->weapon != 0 && player->weapon->model->hash == 0x6800B8FD && GADGET_IsModInstalled__FUiUi(5, 10);
}

static __inline__ int IsMoby(const CollSurfaceInfo *surface)
{
    return surface->type == 2;
}

static __inline__ int TakesFootprint(const CollSurfaceInfo *surface)
{
    return !IsMoby(surface) || surface->moby->model->kind == 5 || surface->moby->model->kind == 4 ||
        surface->moby->model->kind == 6;
}

void Ratchet_UpdateFootsteps__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (self->model->handlers->getGround) {
        VEC3 normal;
        CollSurfaceInfo ground;

        if (self->model->handlers->getGround(0, &normal, &ground, self) && !(self->flags & 0x20) && self->model != 0) {
            PLAYER *player = g_pRatchetPlayer;
            int type = Footstep_GetType__FPC13GDE_AnimEvent(event);
            VEC3 foot, start, down;
            CollSurfaceInfo surface;
            VEC3 point;
            MATRIX4 print;
            float distance;
            int hit;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &foot, D_L03_002D7FB8[IsRightFoot(type)], 1, 0);
            AddScaled(&start, &foot, (VEC3 *)&self->matrix.row[1], 0.3f);
            Negate(&down, (VEC3 *)&self->matrix.row[1]);
            distance = 0.0f;
            surface.type = 0;
            hit = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &surface, &start, &down, 1.0f, 0x838, 0, 0, 0);
            Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(self, event, &D_L03_003DA838, hit ? &surface : 0);
            if (surface.type && HasFootprintMod(player) && (unsigned char)TakesFootprint(&surface)) {
                AddScaled(&point, &start, &down, distance - 0.02f);
                Copy((VEC3 *)&print.row[3], &point);
                Copy((VEC3 *)&print.row[1], &surface.normal);
                Cross((VEC3 *)&print.row[2], (VEC3 *)&self->matrix.row[2], (VEC3 *)&print.row[1]);
                Normalize((VEC3 *)&print.row[2]);
                Cross((VEC3 *)&print.row[0], (VEC3 *)&print.row[1], (VEC3 *)&print.row[2]);
                ShockRocket_SpawnFootprint__FP4MobyP7MATRIX4PC15CollSurfaceInfob(player->weapon, &print, &surface, IsLeftFoot(type));
            }
        }
    }
}
