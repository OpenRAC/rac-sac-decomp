/* PostAnimCallback__11StaticTrailP4Moby -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits sparks from every bone of the midge and leaves a footprint when one of
 * its feet touches the ground. The position summed from the offset
 * after the loop is stored but never read; the retail code computes and stores
 * it as well.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct StaticTrailVtable {
    char pad_00[0x18];
    short startDelta;           /* 0x18 */
    short startIndex;
    int (*start)(void *self, Moby *moby);
    short killDelta;            /* 0x20 */
    short killIndex;
    int (*kill)(void *self, Moby *moby);
    short updateDelta;          /* 0x28 */
    short updateIndex;
    void (*update)(void *self);
} StaticTrailVtable;

typedef struct StaticTrail {
    int unk_00;
    int unk_04;
    const StaticTrailVtable *vtable; /* 0x08 */
    unsigned char active;       /* 0x0C */
    char pad_0D[0x3];
    int unk_10;
    Moby *moby;                 /* 0x14 */
    float unk_18;               /* 0x18 */
    float emission;             /* 0x1C */
    int unk_20;
    struct StaticTrail *next;   /* 0x24 */
} StaticTrail;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
} DUST_SphereEmitter;

extern VEC3 g_StaticTrail_offset;
extern int D_L19_00279150;                      /* spark particle system */
extern DUST_SphereEmitter D_L19_00279158;       /* spark emitter */
extern int D_L19_00279184;                      /* footprint decal */
extern char D_L19_00279240[];                   /* footprint colour ramp */
extern char D_L19_00279260[];                   /* footprint volume */

extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(
    const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(
    int system, const DUST_SphereEmitter *emitter, int count, float first, float step);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *surface, const VEC3 *pos, float distance, int mask, int flags);
extern void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
    int kind, MATRIX4 *matrix, const CollSurfaceInfo *surface, const void *ramp, const void *volume,
    int flag, float scale);

static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *emission, float rate)
{
    float before = *emission;
    float step;
    float total;
    float count;

    if (rate != 0.0f) {
        step = 1.0f / rate;
    } else {
        step = 0.0f;
    }
    total = before + rate;
    count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(
            system, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void SetRow(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetFootprintMatrix(MATRIX4 *out, const Moby *moby)
{
    const VEC4 *up = &moby->up;

    CopyMatrix(out, (const MATRIX4 *)moby);
    SetRow(&out->row[0], up->x, up->y, up->z);
    SetRow(&out->row[2], -moby->right.x, -moby->right.y, -moby->right.z);
}

void PostAnimCallback__11StaticTrailP4Moby(StaticTrail *self, Moby *moby)
{
    VEC3 pos;
    VEC3 foot;
    CollSurfaceInfo surface;
    MATRIX4 leftMatrix;
    MATRIX4 rightMatrix;
    float leftHeight;
    float rightHeight;
    float time;
    unsigned int i;

    for (i = 0; i < MOBY_GetBoneCount__FPC4Moby(moby); i++) {
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, i, 1, 0);
        D_L19_00279158.pos.x = pos.x;
        D_L19_00279158.pos.y = pos.y;
        D_L19_00279158.pos.z = pos.z;
        EmitAtRate(D_L19_00279150, &D_L19_00279158, &self->emission, 0.6f);
    }

    CopyPosition(&pos, &moby->pos);
    AddScaled(&pos, &moby->up, g_StaticTrail_offset.x);
    AddScaled(&pos, &moby->forward, g_StaticTrail_offset.y);
    AddScaled(&pos, &moby->right, g_StaticTrail_offset.z);

    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (time > 2.0f / 30.0f && time < 4.0f / 30.0f) {
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &foot, 11, 1, 0);
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &leftHeight, &surface, &foot, 1.0f, 0x828, 0)) {
            SetFootprintMatrix(&leftMatrix, moby);
            Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
                D_L19_00279184, &leftMatrix, &surface, D_L19_00279240, D_L19_00279260, 0, 0.0f);
        }
    }
    if (time > 27.0f / 30.0f && time < 29.0f / 30.0f) {
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &foot, 7, 1, 0);
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &rightHeight, &surface, &foot, 1.0f, 0x828, 0)) {
            SetFootprintMatrix(&rightMatrix, moby);
            Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
                D_L19_00279184, &rightMatrix, &surface, D_L19_00279240, D_L19_00279260, 0, 0.0f);
        }
    }
}
