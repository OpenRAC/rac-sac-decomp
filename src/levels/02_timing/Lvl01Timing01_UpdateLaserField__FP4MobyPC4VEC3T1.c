/* Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1 -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spreads the four beams of the laser field along the given direction, each one
 * reaching across the corridor at a height that moves in a sine wave.
 *
 * The retail code itself computes and stores middle and center without ever
 * reading them, and stores the y of end before replacing it with the wave height.
 *
 * Adapted from rac-sac-decomp src/levels/02_timing/Lvl01Timing02_UpdateLaserField__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0xC0];
    VEC3 start;                 /* 0xC0 */
    VEC3 end;                   /* 0xCC */
    char pad_D8[0x3C];
} SecurityLaserBeam;

typedef struct CurveData {
    int count;                  /* 0x00 */
    VEC4 *points;               /* 0x04 */
    float *length;              /* 0x08 */
} CurveData;

typedef struct LaserFieldLinks {
    char pad_00[8];
    CurveData *curve;           /* 0x08 */
    char pad_0C[4];
    unsigned char section;      /* 0x10 */
} LaserFieldLinks;

typedef struct LaserFieldState {
    SecurityLaserBeam lasers[4];    /* 0x000 */
} LaserFieldState;

typedef struct Moby {
    char pad_00[0x54];
    LaserFieldLinks *links;     /* 0x54 */
    LaserFieldState *state;     /* 0x58 */
    char pad_5C[0x14];
    float phase;                /* 0x70 */
} Moby;

extern const float D_L02_002499E0[];
extern float sinf(float x);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void AddScaledXZ(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

void Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *across, const VEC3 *along)
{
    LaserFieldLinks *links = self->links;
    LaserFieldState *state = self->state;
    VEC3 first, second, middle;
    float spacing;
    unsigned int i;

    AddScaled(&first, (const VEC3 *)&links->curve->points[0], across, -3.0f);
    AddScaled(&second, (const VEC3 *)&links->curve->points[1], across, -3.0f);
    spacing = *links->curve->length * (1.0f / 3.0f);
    Set(&middle, (second.x - first.x) * 0.5f, (second.y - first.y) * 0.5f, (second.z - first.z) * 0.5f);
    for (i = 0; i < 4; i++) {
        SecurityLaserBeam *laser = &state->lasers[i];
        VEC3 *start = &laser->start;
        VEC3 *end = &laser->end;
        VEC3 center;

        AddScaled(start, &first, along, spacing * i);
        AddScaled(end, start, across, 6.0f);
        start->y = end->y = D_L02_002499E0[links->section] + sinf(self->phase + i * (5.0f * (1.0f / 3.0f))) * 0.9f;
        AddScaledXZ(&center, (const VEC3 *)&links->curve->points[0], along, spacing * i);
        center.y = start->y;
    }
}
