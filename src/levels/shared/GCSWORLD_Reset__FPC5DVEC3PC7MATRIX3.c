/* GCSWORLD_Reset__FPC5DVEC3PC7MATRIX3 -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the global camera-rig state from a position record and the
 * caller's basis record: copies the position twice, converts it to floats,
 * rebuilds the basis copies, registers the rig with the camera system and
 * clears the key slots.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1324A0.c.
 */
typedef struct L3 {
    double x;
    double y;
    double z;
} L3;

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Rec {
    V3 a;
    V3 b;
    V3 c;
    int n[3];
} Rec;

typedef struct G0 {
    L3 a;
    L3 b;
    V3 v;
    V3 v2;
    Rec rec;
    Rec rec2;
    V3 w;
    char padB4[0xD8 - 0xB4];
    V3 zv;
    char padE4[0xFC - 0xE4];
    char arg[4];
    char pad100[0x148 - 0x100];
    V3 recs[3];
} G0;

typedef struct Tail {
    V3 p;
    V3 q;
    char pad18[0xB8 - 0x18];
    char flag;
} Tail;

extern G0 g_gcs_world;
extern Tail D_L24_003A30E4;

extern float dptofp(double v);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX3(Rec *a0, Rec *a1);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int index, int first, int second);
extern void CAMERA_ReturnMatrix43WithFovUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void GCSWORLD_ResetTies__FPC4VEC3(V3 *a0);

static __inline__ void CopyL3(L3 *d, L3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyV3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set3(V3 *d, float v)
{
    d->x = v;
    d->y = v;
    d->z = v;
}

void GCSWORLD_Reset__FPC5DVEC3PC7MATRIX3(L3 *src, Rec *rec)
{
    V3 *p;
    V3 *pv;
    float fx;
    float fy;
    float fz;

    CopyL3(&g_gcs_world.a, src);
    CopyL3(&g_gcs_world.b, src);
    pv = &g_gcs_world.v;
    fx = dptofp(g_gcs_world.a.x);
    fy = dptofp(g_gcs_world.a.y);
    fz = dptofp(g_gcs_world.a.z);
    pv->x = fx;
    pv->y = fy;
    pv->z = fz;
    CopyV3(&g_gcs_world.v2, pv);
    Set3(&g_gcs_world.zv, 0.0f);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX3(&g_gcs_world.rec, rec);
    g_gcs_world.rec2 = g_gcs_world.rec;
    CopyV3(&g_gcs_world.w, (V3 *)g_gcs_world.rec2.n);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, (int)CAMERA_ReturnMatrix43WithFovUpdateCallback__FPfT014CameraSystemIDPv, (int)g_gcs_world.arg);
    GCSWORLD_ResetTies__FPC4VEC3(&g_gcs_world.v);
    p = g_gcs_world.recs;
    do {
        p->z = 0.0f;
        p->x = 0.0f;
        p->y = 0.0f;
        p++;
    } while ((int)p < (int)(g_gcs_world.recs + 3));
    Set3(&D_L24_003A30E4.p, 0.0f);
    Set3(&D_L24_003A30E4.q, 0.0f);
    D_L24_003A30E4.flag = 0;
}
