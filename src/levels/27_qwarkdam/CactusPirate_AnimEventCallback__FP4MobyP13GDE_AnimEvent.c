/* CactusPirate_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the footstep events of the pirate's animations: leaves a footprint
 * and a flat splash under the foot in one mode, a puff of particles otherwise.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int type;              /* 0x24 */
    unsigned int flags;             /* 0x28 */
} GDE_AnimEvent;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[8];
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

#define ANIM_EVENT_FOOTSTEP 0x5F660CB5
#define FOOT_LEFT 4
#define FOOT_RIGHT 8

extern const VEC3 G_UpVector;
extern const VEC3 D_L27_00242728;   /* left foot, in the pirate's space */
extern const VEC3 D_L27_00242718;   /* right foot */
extern const VEC3 D_L27_00240C88;
extern int D_L27_0020B4B4;
extern int D_L27_0020B4B8;
extern int D_L27_0020B4BC;
extern char D_L27_0020B570[];
extern char D_L27_0020B638[];
extern char D_L27_0020B658[];
extern char D_L27_002426D0[];

extern void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
    int kind, void *matrix, void *surface, void *ramp, void *circle, int flag, float scale);
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
    int system, const VEC4 *pos, const VEC4 *normal, const void *params);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int system, const void *config, const VEC3 *volume, const VEC3 *velocity, int count, float a, float b);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void SetVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVec(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

/* Moves a point from the space of a matrix to the world. */
static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *local)
{
    AddScaled(out, (const VEC3 *)&m->pos, (const VEC3 *)&m->right, local->x);
    AddScaled(out, out, (const VEC3 *)&m->up, local->y);
    AddScaled(out, out, (const VEC3 *)&m->forward, local->z);
}

/* Leaves a footprint and a splash; the print is the pirate's matrix given a quarter turn. */
static __inline__ void SpawnFootprint(const Moby *self, const GDE_AnimEvent *event)
{
    MATRIX4 foot;
    CollSurfaceInfo surface;

    CopyMatrix(&foot, &self->matrix);
    SetVec((VEC3 *)&foot.right, (const VEC3 *)&self->matrix.forward);
    NegateVec((VEC3 *)&foot.forward, (const VEC3 *)&self->matrix.right);
    if (event->flags & FOOT_LEFT)
        TransformPoint((VEC3 *)&foot.pos, &self->matrix, &D_L27_00242728);
    else if (event->flags & FOOT_RIGHT)
        TransformPoint((VEC3 *)&foot.pos, &self->matrix, &D_L27_00242718);

    surface.kind = 1;
    SetVec(&surface.normal, &G_UpVector);
    Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
        D_L27_0020B4B8, &foot, &surface, D_L27_0020B638, D_L27_0020B658, 0, 0.0f);
    SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
        D_L27_0020B4BC, &foot.pos, &self->matrix.forward, D_L27_002426D0);
}

/* Raises a puff of particles under the foot. */
static __inline__ void SpawnPuff(const Moby *self, const GDE_AnimEvent *event)
{
    VEC3 pos;
    VEC3 velocity;

    if (event->flags & FOOT_LEFT)
        TransformPoint(&pos, &self->matrix, &D_L27_00242728);
    else if (event->flags & FOOT_RIGHT)
        TransformPoint(&pos, &self->matrix, &D_L27_00242718);

    velocity = D_L27_00240C88;
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
        D_L27_0020B4B4, D_L27_0020B570, &pos, &velocity, 1, 0.0f, 0.0f);
}

int CactusPirate_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (event->type == ANIM_EVENT_FOOTSTEP) {
        if (self->mode == 3)
            SpawnFootprint(self, event);
        else
            SpawnPuff(self, event);
    }
    return 0;
}
