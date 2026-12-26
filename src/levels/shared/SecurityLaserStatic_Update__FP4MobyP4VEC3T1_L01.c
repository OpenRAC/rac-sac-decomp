/* SecurityLaserStatic_Update__FP4MobyP4VEC3T1 -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bursts and scorch marks of a static laser and tests its beam against
 * the player; on a hit returns 1 with the point hit and the direction of the beam.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct MobyCollPrim MobyCollPrim;
typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef void (*RenderCallback)(const DRAW_RenderContext *context, void *data);

typedef struct MobyCollision {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyCollision *collision; /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[0x14];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float length;                   /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SecurityLaserStaticParams {
    unsigned char field_00;         /* 0x00 */
    unsigned char scorch;           /* 0x01 */
} SecurityLaserStaticParams;

typedef struct SecurityLaserStaticState {
    char pad_00[0xCC];
    VEC3 start;                     /* 0xCC */
} SecurityLaserStaticState;

extern PLAYER *g_pActivePlayer;

extern void SecurityLaserStatic_BurstsAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void SecurityLaserStatic_BurstsRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void SecurityLaserStatic_StaticScorchRenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    RenderCallback callback, void *data, unsigned int layer);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
    float *distance, VEC3 *normal, const VEC3 *start, const VEC3 *direction, float length,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

static __inline__ unsigned char CollideRay(float *distance, VEC3 *normal, const VEC3 *direction,
                                           const VEC3 *start, float length, const Moby *moby)
{
    const MobyCollision *collision = moby->type->forms[moby->form].collision;

    return MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
        distance, normal, start, direction, length, collision->prims, collision->count,
        (const MATRIX4 *)moby);
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *start, const VEC3 *direction, float t)
{
    out->x = start->x + direction->x * t;
    out->y = start->y + direction->y * t;
    out->z = start->z + direction->z * t;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int SecurityLaserStatic_Update__FP4MobyP4VEC3T1(Moby *self, VEC3 *point, VEC3 *direction)
{
    SecurityLaserStaticState *state = self->state;
    SecurityLaserStaticParams *params = self->params;

    if (self->phase == 1) {
        VEC3 normal;
        float distance;

        if (params->scorch)
            DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                SecurityLaserStatic_BurstsAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv,
                state, 0);
        else
            DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                SecurityLaserStatic_BurstsRenderCallback__FPC18DRAW_RenderContextPv, state, 0);
        if (CollideRay(&distance, &normal, &self->up, &state->start, self->length,
                       g_pActivePlayer->moby)) {
            PointAlong(point, &state->start, &self->up, distance);
            CopyVector(direction, &self->up);
            return 1;
        }
    } else if (params->scorch) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            SecurityLaserStatic_StaticScorchRenderCallback__FPC18DRAW_RenderContextPv, state, 0);
    }
    return 0;
}
