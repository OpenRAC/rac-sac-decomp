/* SimpleSpark_Shower__FPC4VEC4PC18SimpleSpark_Paramsb -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a random number of sparks, each in a random heading and at an
 * elevation taken from the angle range of the parameters.
 * The retail code adds the lower limit of the heading although it is zero.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0DC828.c.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SimpleSpark_Params {
    int minCount;   /* 0x00 */
    int maxCount;   /* 0x04 */
    float minAngle; /* 0x08 */
    float maxAngle; /* 0x0C */
} SimpleSpark_Params;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb(const VEC4 *position, const VEC4 *direction,
                                                                 const SimpleSpark_Params *params, int force);

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandomCount(int lo, int hi)
{
    return lo + RandomBelow(hi - lo);
}

void SimpleSpark_Shower__FPC4VEC4PC18SimpleSpark_Paramsb(const VEC4 *position, const SimpleSpark_Params *params, int force)
{
    VEC4 direction;
    float elevation;
    float flat;
    float heading;
    int n;
    int i;

    n = RandomCount(params->minCount, params->maxCount);
    for (i = 0; i < n; i++) {
        elevation = RandRange(params->minAngle, params->maxAngle);
        heading = RandRange(0.0f, 6.2831855f);
        flat = cosf(elevation);
        direction.x = flat * cosf(heading);
        direction.y = sinf(elevation);
        direction.z = flat * sinf(heading);
        direction.w = 0.0f;
        SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb(position, &direction, params, force);
    }
}
