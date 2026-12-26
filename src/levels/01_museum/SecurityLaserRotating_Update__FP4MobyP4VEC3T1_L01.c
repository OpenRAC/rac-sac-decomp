/* SecurityLaserRotating_Update__FP4MobyP4VEC3T1 -- 1204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a rotating security laser and keeps it in the world grid. While it runs, its beam
 * is cut at the first obstacle, drawn, given its sound and tested against the player's
 * collision shapes, giving the point and the direction of the hit.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SecurityLaserStatic_Init__FP4Moby.c.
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

typedef struct MATRIX3 MATRIX3;
typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyColl {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    const MobyColl *collision;      /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct SecurityLaserParams {
    float height;                   /* 0x00 */
} SecurityLaserParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    SecurityLaserParams *params;    /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float length;                   /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[8];
    unsigned short flags;                       /* 0x0C */
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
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

    if (form->collision != 0)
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void MoveTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

/* One beam with its particle and line groups. */
typedef struct SecurityLaserBeam {
    char pad_000[0xC0];
    VEC3 from;                      /* 0x0C0 */
    VEC3 to;                        /* 0x0CC */
    char pad_0D8[0x19];
    unsigned char unk_F1;           /* 0x0F1 */
    char pad_0F2[0x22];
} SecurityLaserBeam;

typedef struct SecurityLaserState {
    void *params;                   /* 0x000 */
    SecurityLaserBeam beam;         /* 0x004 */
    VEC3 center;                    /* 0x118 */
    SoundHandle sound;              /* 0x124 */
    VEC3 normal;                    /* 0x128 */
    WorldGridTransientLink link;    /* 0x134 */
} SecurityLaserState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef void (*RenderCallback)(const DRAW_RenderContext *context, void *data);

extern PLAYER *g_pActivePlayer;
extern const MATRIX3 D_L01_003B26B0;
extern SoundHandle G_invalidSoundHandle;

extern void MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4(MATRIX4 *out, const MATRIX3 *a,
                                                     const MATRIX4 *b);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
    float *outDistance, VEC3 *outNormal, const VEC3 *origin, const VEC3 *dir, float length,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(RenderCallback callback,
                                                                         void *data,
                                                                         unsigned int flags);
extern void SecurityLaserRotating_RenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(
    SecurityLaserBeam *beam, const VEC3 *axis);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const VEC3 *pos, float volume, float pitch,
                                                         int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

/* Point at a distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Hides an object from collision queries, or shows it again. */
static __inline__ void HideTransient(WorldGridTransientLink *link)
{
    link->flags |= 8;
}

static __inline__ void ShowTransient(WorldGridTransientLink *link)
{
    link->flags &= ~8;
}

int SecurityLaserRotating_Update__FP4MobyP4VEC3T1(Moby *self, VEC3 *hitPos, VEC3 *hitDir)
{
    SecurityLaserState *state = self->state;
    SecurityLaserParams *params = self->params;
    int hit;

    MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4(&self->matrix, &D_L01_003B26B0, &self->matrix);
    PointAlong((VEC3 *)&self->matrix.row[3], &state->center, (VEC3 *)&self->matrix.row[2],
               params->height);
    MoveTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    hit = 0;
    if (self->mode == 1) {
        CollSurfaceInfo info;
        VEC3 normal;
        VEC3 middle;
        float distance;
        unsigned char touched;
        Moby *player;
        const MobyColl *collision;

        PointAlong(&state->beam.from, (VEC3 *)&self->matrix.row[3],
                   (VEC3 *)&self->matrix.row[2], 0.15f);
        HideTransient(&state->link);
        MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &self->length, &info, &state->beam.from, (VEC3 *)&self->matrix.row[2], 40.0f, 0x28, 0,
            0, 0);
        ShowTransient(&state->link);
        PointAlong(&state->beam.to, &state->beam.from, (VEC3 *)&self->matrix.row[2],
                   self->length);
        CopyVec3(&state->normal, &info.normal);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            SecurityLaserRotating_RenderCallback__FPC18DRAW_RenderContextPv, state, 0);
        SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(
            &state->beam, (VEC3 *)&self->matrix.row[1]);

        player = g_pActivePlayer->moby;
        collision = player->type->forms[player->form].collision;
        touched = MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
            &distance, &normal, &state->beam.from, (VEC3 *)&self->matrix.row[2], self->length,
            collision->prims, collision->count, &player->matrix);
        if (touched) {
            hit = 1;
            PointAlong(hitPos, &state->beam.from, (VEC3 *)&self->matrix.row[2], distance);
            CopyVec3(hitDir, (VEC3 *)&self->matrix.row[2]);
        }
        if (!SOUND_IsHandleValid__FUi(state->sound.id)) {
            PointAlong(&middle, &state->beam.from, (VEC3 *)&self->matrix.row[2],
                       self->length * 0.5f);
            state->sound.id = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x89EC6BAB, 0xC757D009, &middle, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
    } else if (SOUND_IsHandleValid__FUi(state->sound.id)) {
        SOUND_StopPositionalSound__FUib(state->sound.id, 0);
        state->sound = G_invalidSoundHandle;
    }
    return hit;
}
