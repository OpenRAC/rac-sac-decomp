/* Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random position on a circle around a centre and moves it to a valid
 * place; when asked, the result is also kept a minimum distance away.
 * The height is written again at the end, over the one set before, and x
 * and z are stored once before the centre is added to them.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct Navigate;

extern int rand(void);
extern float sqrtf(float x);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate, VEC4 *pos, unsigned char *moved,
                                                          unsigned int flags);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.65661287e-10f);
}

/* A random value between minus and plus the extent. */
static __inline__ float RandomSpread(float extent)
{
    return RandomRange(-extent, extent);
}

/* Pushes a point out to a minimum distance from a centre. */
static __inline__ void KeepAway(VEC4 *pos, const VEC4 *center, float distance)
{
    float posX = pos->x;
    float posY = pos->y;
    float posZ = pos->z;
    float centerX = center->x;
    float centerY = center->y;
    float centerZ = center->z;
    float x = posX - centerX;
    float y = posY - centerY;
    float z = posZ - centerZ;
    float len2 = x * x + y * y + z * z;

    if (len2 >= distance * distance) {
        return;
    }
    if (len2 < 1.00000011e-06f) {
        pos->y = pos->y + distance;
    } else {
        float len = sqrtf(len2);
        float scale;

        scale = distance / len;
        pos->x = centerX + x * scale;
        pos->y = centerY + y * scale;
        pos->z = centerZ + z * scale;
    }
}

void Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb(VEC4 *center, VEC4 *out, struct Navigate *navigate, int nearby)
{
    float radius;

    out->y = center->y;
    radius = RandomRange(1.0f, 2.5f);
    out->z = RandomSpread(radius);
    out->x = RandomSpread(sqrtf(radius * radius - out->z * out->z));
    out->x += center->x;
    out->z += center->z;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, out, 0, 0);
    if (nearby) {
        KeepAway(out, center, 1.0f);
    }
    out->y = center->y;
}
