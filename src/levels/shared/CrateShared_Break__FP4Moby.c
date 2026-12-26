/* CrateShared_Break__FP4Moby -- 1200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the breaking sound of a crate and emits its smoke: two outer puffs
 * from random points around the crate, drifting at random speeds along the
 * camera's right axis, and one centre puff half a unit above its origin.
 * The centre puff's volume is built in the storage of the outer puffs' position.
 * As in the original code, the camera flag is tested twice when the axis is
 * chosen, and one random number per outer puff is drawn and not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CAC80.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} Moby;

typedef struct {
    float unk_00;         /* 0x00 */
    float unk_04;         /* 0x04 */
    float unk_08;         /* 0x08 */
    float unk_0C;         /* 0x0C */
    unsigned int unk_10;  /* 0x10 */
    unsigned char unk_14; /* 0x14 */
} CrateSound;

typedef struct {
    int unk_00;      /* 0x00 */
    int outerSmoke;  /* 0x04 */
    int centerSmoke; /* 0x08 */
} CrateEmitters;

typedef struct {
    VEC3 pos; /* 0x00 */
} GENPAR_PointVolume;

extern CrateSound D_L01_002AE928;
extern CrateEmitters D_L01_003B18E0;
extern char D_L01_0026CBB0;
extern char D_L01_0026CBF8;
extern unsigned char g_cam_HasBeenUpdated;
extern char g_cam_worldMat[];
extern char g_identityMatrix[];

extern int rand(void);
extern void *memset(void *dst, int value, unsigned int size);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, VEC4 *pos, unsigned int e,
                                              unsigned char f);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, Moby *m, VEC4 *v);
extern void GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int emitter, char *config, GENPAR_PointVolume *volume, VEC4 *velocity, int count, float a, float b);
extern void GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(
    int emitter, char *config, GENPAR_PointVolume *volume, int count, float a, float b);

static __inline__ VEC4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return (VEC4 *)g_cam_worldMat;
    }
    return 0;
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return Random() * range + lo;
}

static __inline__ int RandomBelow(int n)
{
    return rand() % n;
}

static __inline__ void AddScaled(VEC4 *o, VEC4 *a, VEC4 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static __inline__ void Scale(VEC4 *o, float k, VEC4 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ GENPAR_PointVolume *SetPoint(GENPAR_PointVolume *o, VEC4 *v)
{
    o->pos = *(VEC3 *)v;
    return o;
}

static __inline__ void Copy(VEC4 *o, VEC4 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
    o->w = v->w;
}

void CrateShared_Break__FP4Moby(Moby *self)
{
    VEC4 drift;
    VEC4 v;
    VEC4 pos;
    GENPAR_PointVolume volume;
    VEC4 *axis;
    float t;
    unsigned int i;

    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AE928.unk_00, D_L01_002AE928.unk_04, D_L01_002AE928.unk_08,
                                       D_L01_002AE928.unk_0C, &self->pos, D_L01_002AE928.unk_10,
                                       D_L01_002AE928.unk_14);
    axis = CameraMatrix() != 0 ? CameraMatrix() : (VEC4 *)g_identityMatrix;
    memset(&v, 0, sizeof(v));
    v.x = axis->x;
    v.z = axis->z;
    drift = v;
    for (i = 0; (float)i < 2.0f; i++) {
        Scale(&v, Random() * 0.06f, &drift);
        v.y = RandomRange(0.0f, 0.02f);
        Copy(&pos, &self->pos);
        t = RandomRange(0.0f, 0.4f);
        if (RandomBelow(2)) {
            t = -t;
        }
        AddScaled(&pos, &pos, &self->right, t);
        t = RandomRange(0.3f, 0.7f);
        AddScaled(&pos, &pos, &self->up, t);
        t = RandomRange(0.0f, 0.4f);
        if (RandomBelow(2)) {
            t = -t;
        }
        AddScaled(&pos, &pos, &self->forward, t);
        if (RandomBelow(2)) {
            v.x = -v.x;
            v.z = -v.z;
        }
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&v, self, &v);
        rand();
        GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff(
            D_L01_003B18E0.outerSmoke, &D_L01_0026CBB0, SetPoint(&volume, &pos), &v, 1, 0.0f, 0.0f);
    }
    Copy(&v, &self->pos);
    v.y += 0.5f;
    GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(
        D_L01_003B18E0.centerSmoke, &D_L01_0026CBF8, SetPoint((GENPAR_PointVolume *)&pos, &v), 1, 0.0f, 0.0f);
}
