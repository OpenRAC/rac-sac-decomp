/* Chuunin_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to the events of the animations: puffs smoke, and leaves the print of the
 * left or right foot on the ground below the enemy. Clones leave no prints.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct NinjaSmokeSpiralGroup {
    char pad_00[0x1C];
} NinjaSmokeSpiralGroup;

typedef struct ChuuninContent {
    char pad_00[0x1B8];
    NinjaSmokeSpiralGroup smoke;    /* 0x1B8 */
} ChuuninContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ChuuninContent *state;          /* 0x58 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
    unsigned int flags;             /* 0x28 */
} GDE_AnimEvent;

extern const VEC3 D_L04_002CB6A0;
extern const VEC3 D_L04_002CB6B0;
extern int D_L04_00288EB8;
extern char D_L04_00289010[];
extern char D_L04_00289030[];

extern void NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi(NinjaSmokeSpiralGroup *group, unsigned int count);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *surface, const VEC3 *pos, float length, int mask, int flags);
extern void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(int kind, MATRIX4 *matrix, const CollSurfaceInfo *surface, const void *ramp, const void *circle, int flag, float scale);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetRow(VEC4 *row, float x, float y, float z, float w)
{
    row->x = x;
    row->y = y;
    row->z = z;
    row->w = w;
}

static __inline__ void SetMatrix(MATRIX4 *m,
    float fx, float fy, float fz, float fw,
    float rx, float ry, float rz, float rw,
    float ux, float uy, float uz, float uw,
    float px, float py, float pz, float pw)
{
    SetRow(&m->forward, fx, fy, fz, fw);
    SetRow(&m->right, rx, ry, rz, rw);
    SetRow(&m->up, ux, uy, uz, uw);
    SetRow(&m->pos, px, py, pz, pw);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out,
        in->forward.x, in->forward.y, in->forward.z, in->forward.w,
        in->right.x, in->right.y, in->right.z, in->right.w,
        in->up.x, in->up.y, in->up.z, in->up.w,
        in->pos.x, in->pos.y, in->pos.z, in->pos.w);
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Moves a point given in the space of a matrix to the world. */
static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->pos, (const VEC3 *)&m->right, v->x);
    AddScaled(out, out, (const VEC3 *)&m->up, v->y);
    AddScaled(out, out, (const VEC3 *)&m->forward, v->z);
}

int Chuunin_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    ChuuninContent *content = self->state;

    if (event->flags & 2) {
        NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi(&content->smoke, 30);
    }
    if (event->id != 0x5F660CB5) {
        return 0;
    }
    if (self->mode != 4) {
        CollSurfaceInfo surface;
        VEC3 pos;
        MATRIX4 matrix;
        float height;

        Copy(&pos, (const VEC3 *)&self->matrix.pos);
        pos.y += 0.5f;
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &surface, &pos, 1.0f, 0x828, 0)) {
            CopyMatrix(&matrix, &self->matrix);
            Copy((VEC3 *)&matrix.right, (const VEC3 *)&self->matrix.forward);
            Negate((VEC3 *)&matrix.forward, (const VEC3 *)&self->matrix.right);
            if (event->flags & 4) {
                TransformPoint((VEC3 *)&matrix.pos, &self->matrix, &D_L04_002CB6A0);
            } else if (event->flags & 8) {
                TransformPoint((VEC3 *)&matrix.pos, &self->matrix, &D_L04_002CB6B0);
            }
            Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(D_L04_00288EB8, &matrix, &surface, D_L04_00289010, D_L04_00289030, 0, 0.0f);
        }
    }
    return 0;
}
