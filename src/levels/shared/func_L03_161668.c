/* func_L03_161668 -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits every object within a quarter unit of two contact points, except one given object, until it meets one that was hit before.
 * Each hit plays a sound, calls the attack's callback and starts an effect; the result tells whether something solid was struck.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_131298.c.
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
    char pad_00[0x20];
    int damageHandler;          /* 0x20 */
    char pad_24[0x27];
    unsigned char material;     /* 0x4B */
} MobyType;

typedef struct {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
} Moby;

typedef struct {
    char pad_00[8];
    int (*onHit)(Moby *moby, Moby *target, VEC3 *point);    /* 0x08 */
    int ignoreFlags;            /* 0x0C */
} HitParams;

typedef struct {
    Moby *mobys[48];            /* 0x00 */
    char pad_C0[6];
    unsigned char count;        /* 0xC6 */
    char pad_C7[2];
    unsigned char touched;      /* 0xC9 */
} HitRecord;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void WrenchShared_PlayHitSound__FP4Moby(Moby *moby);
extern void func_L03_161648(Moby *moby, VEC4 *point);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in, float w)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = w;
}

static __inline__ unsigned char StartHitEffect(Moby *moby, const VEC3 *point)
{
    VEC4 position;

    SetPoint(&position, point, 1.0f);
    func_L03_161648(moby, &position);
    return 1;
}

int func_L03_161668(int state, Moby *moby, Moby *ignored, VEC3 *points, HitParams *params)
{
    HitRecord *record = (HitRecord *)state;
    Moby *found[32];
    unsigned int pointIndex;
    int i;
    unsigned int j;
    int count;
    int solid;

    solid = 0;
    for (pointIndex = 0; pointIndex < 2; pointIndex++) {
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            found, 32, &points[pointIndex], 0.25f, 0x129, 0x101, params->ignoreFlags, 1);
        for (i = 0; i < count; i++) {
            if (found[i] == ignored) {
                continue;
            }
            for (j = 0; j < record->count; j++) {
                if (record->mobys[j] == found[i]) {
                    goto nextPoint;
                }
            }
            WrenchShared_PlayHitSound__FP4Moby(moby);
            if (found[i]->type->damageHandler) {
                if (params->onHit(moby, found[i], &points[pointIndex]) == 4) {
                    solid = 1;
                }
            }
            record->touched = StartHitEffect(moby, &points[pointIndex]);
            if (found[i]->type->material == 4) {
                solid = 1;
            }
        }
nextPoint:;
    }
    return solid;
}
