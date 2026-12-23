/* SensorDog_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the bound of the sensor dog's motion along its navigation path, with a
 * one-point curve at its position, and scales the result by the group count.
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
} VEC4;


typedef struct Curve {
    int unk_00;
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    short count;                    /* 0x14 */
} Curve;

typedef struct Navigate {
    char pad_00[0x4D];
    unsigned char unk_4D;           /* 0x4D */
} Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *params;               /* 0x54 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);
extern int Navigate_GetCollisionMotionBound__FP4VEC3T0PC4MobyPC8NavigatePC5Curve(VEC3 *min, VEC3 *max,
    const Moby *moby, const Navigate *navigate, const Curve *curve);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

int SensorDog_GetCollisionMotionBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *self)
{
    Curve curve;
    VEC4 point;
    const Navigate *navigate = self->params;
    int count;

    memset(&curve, 0, sizeof(curve));
    curve.count = 1;
    SetPoint(&point, &self->pos);
    curve.points = &point;
    count = 1;
    if (navigate->unk_4D != 0) {
        count = navigate->unk_4D;
    }
    return count * Navigate_GetCollisionMotionBound__FP4VEC3T0PC4MobyPC8NavigatePC5Curve(min, max, self,
        navigate, &curve);
}
