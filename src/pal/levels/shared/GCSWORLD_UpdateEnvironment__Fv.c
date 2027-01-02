/* GCSWORLD_UpdateEnvironment__Fv -- 616 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the origin of the world: the smoothed step from the old origin becomes
 * the new movement of the ties, the origin advances by it, and the ties and the
 * sky follow.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct DVEC3 { double x, y, z; } DVEC3;

/* One axis of the critically damped follower. */
typedef struct Spring {
    float value;                /* 0x00 */
    float speed;                /* 0x04 */
    float target;               /* 0x08 */
} Spring;

typedef struct GcsWorld {
    DVEC3 origin;               /* 0x000 */
    DVEC3 lastOrigin;           /* 0x018 */
    VEC3 originF;               /* 0x030 */
    char pad_03C[0x60];
    VEC3 skyPos;                /* 0x09C */
    char pad_0A8[0xC];
    VEC3 move;                  /* 0x0B4 */
    VEC3 tieMove;               /* 0x0C0 */
    VEC3 lastMove;              /* 0x0CC */
    char pad_0D8[0x70];
    Spring springs[3];          /* 0x148 */
    unsigned char still;        /* 0x16C */
} GcsWorld;

extern GcsWorld g_gcs_world;
extern const char D_L24_00259B80[];

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void GCSWORLD_MoveTies__FPC4VEC3(const VEC3 *move);
extern void LEVEL_SetSkyPos__FUiPC4VEC3(unsigned int index, const VEC3 *pos);

static __inline__ void SubDVec(DVEC3 *out, const DVEC3 *a, const DVEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddDVec(DVEC3 *out, const DVEC3 *a, const DVEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float *Axis(VEC3 *v, int i)
{
    return &v->x + i;
}

static __inline__ void SetVec(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void FillVec(VEC3 *out, float v)
{
    out->x = v;
    out->y = v;
    out->z = v;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    *out = *v;
}

static __inline__ void NegVec(VEC3 *out, const VEC3 *v)
{
    SetVec(out, -v->x, -v->y, -v->z);
}

static __inline__ void ToFloatVec(VEC3 *out, const DVEC3 *v)
{
    SetVec(out, (float)v->x, (float)v->y, (float)v->z);
}

static __inline__ void ToDoubleVec(DVEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void UpdateSpring(Spring *spring)
{
    float speed = spring->speed;
    float offset = spring->value - spring->target;
    float moved;

    speed += offset * (15.0f * (1.0f / 25.0f));
    speed *= 0.606531024f;
    offset *= 0.606531024f;
    moved = speed + offset;
    spring->speed = speed - moved * (15.0f * (1.0f / 25.0f));
    spring->value = moved + spring->target;
}

void GCSWORLD_UpdateEnvironment__Fv(void)
{
    DVEC3 step;
    VEC3 stepF;
    int i;

    SubDVec(&step, &g_gcs_world.origin, &g_gcs_world.lastOrigin);
    ToFloatVec(&stepF, &step);
    for (i = 0; i < 3; i++) {
        g_gcs_world.springs[i].value = 0.0f;
        g_gcs_world.springs[i].target = *Axis(&stepF, i);
        UpdateSpring(&g_gcs_world.springs[i]);
        *Axis(&stepF, i) = g_gcs_world.springs[i].value;
    }
    ToDoubleVec(&step, &stepF);
    if (g_gcs_world.still) {
        FillVec(&g_gcs_world.move, 0.0f);
    } else {
        NegVec(&g_gcs_world.move, &stepF);
        g_gcs_world.tieMove = g_gcs_world.move;
    }
    CopyVec(&g_gcs_world.lastMove, &g_gcs_world.tieMove);
    AddDVec(&g_gcs_world.origin, &g_gcs_world.lastOrigin, &step);
    SetVec(&g_gcs_world.originF, (float)g_gcs_world.origin.x, (float)g_gcs_world.origin.y, (float)g_gcs_world.origin.z);
    PROFILER_BeginBlock__FPCcUi(D_L24_00259B80, 0);
    GCSWORLD_MoveTies__FPC4VEC3(&g_gcs_world.move);
    PROFILER_EndBlock__FPCc(D_L24_00259B80);
    LEVEL_SetSkyPos__FUiPC4VEC3(0, &g_gcs_world.skyPos);
}
