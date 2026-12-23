/* SecurityLaserOmni_Update__FP4MobyP4VEC3T1 -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the drawing of every beam of a running laser and tests each one against the
 * player's collision shapes, giving the point and the direction of the last hit. A
 * stopped laser only keeps drawing its scorch marks.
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

typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyColl {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    MobyCollPrim *prims;            /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyColl *collision;            /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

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

/* A beam of the omnidirectional laser, with its aim and the surface it burns. */
typedef struct OmniLaser {
    SecurityLaserBeam beam;         /* 0x000 */
    VEC3 dir;                       /* 0x114 */
    float length;                   /* 0x120 */
    VEC3 normal;                    /* 0x124 */
} OmniLaser;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct SecurityLaserState {
    void *params;                   /* 0x00 */
    OmniLaser *lasers;              /* 0x04 */
    int count;                      /* 0x08 */
    WorldGridIntersectResult link;  /* 0x0C */
    unsigned char scorched;         /* 0x14 */
    char pad_15[3];
    SoundHandle sound;              /* 0x18 */
} SecurityLaserState;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef void (*RenderCallback)(const DRAW_RenderContext *context, void *data);

extern PLAYER *g_pActivePlayer;

extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(RenderCallback callback,
                                                                         void *data,
                                                                         unsigned int flags);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
    float *outDistance, VEC3 *outNormal, const VEC3 *origin, const VEC3 *dir, float length,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern void SecurityLaserOmni_BurstsAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void SecurityLaserOmni_EndBurstAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void SecurityLaserOmni_StaticScorchRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);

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

int SecurityLaserOmni_Update__FP4MobyP4VEC3T1(Moby *self, VEC3 *hitPos, VEC3 *hitDir)
{
    SecurityLaserState *state = self->state;

    if (self->phase == 1) {
        Moby *player = g_pActivePlayer->moby;
        int hit = 0;
        int i;

        for (i = 0; i < state->count; i++) {
            OmniLaser *laser = &state->lasers[i];
            VEC3 normal;
            float distance;
            unsigned char touched;
            const MobyColl *collision;

            if (i == 0)
                DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                    SecurityLaserOmni_BurstsAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv,
                    laser, 0);
            else
                DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                    SecurityLaserOmni_EndBurstAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv,
                    laser, 0);
            collision = player->type->forms[player->form].collision;
            touched = MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
                &distance, &normal, &laser->beam.from, &laser->dir, laser->length, collision->prims,
                collision->count, &player->matrix);
            if (touched) {
                hit = 1;
                PointAlong(hitPos, &laser->beam.from, &laser->dir, distance);
                CopyVec3(hitDir, &laser->dir);
            }
        }
        return hit;
    }
    if (state->scorched) {
        int i;

        for (i = 0; i < state->count; i++)
            DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                SecurityLaserOmni_StaticScorchRenderCallback__FPC18DRAW_RenderContextPv,
                &state->lasers[i], 0);
    }
    return 0;
}
