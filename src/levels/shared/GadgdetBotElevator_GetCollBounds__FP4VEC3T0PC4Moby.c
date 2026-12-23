/* GadgdetBotElevator_GetCollBounds__FP4VEC3T0PC4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Box swept by the elevator between its two ends: from its collision center to the
 * same point moved up by its travel height.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
} Moby;

typedef struct ElevatorParams {
    float height;                   /* 0x00 */
} ElevatorParams;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *center, const Moby *moby);

static __inline__ void MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Sort(float *lo, float *hi)
{
    if (*lo > *hi) {
        float t = *lo;

        *lo = *hi;
        *hi = t;
    }
}

int GadgdetBotElevator_GetCollBounds__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *self)
{
    const ElevatorParams *params = self->params;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(min, self))
        return 0;
    MulAdd(max, min, (const VEC3 *)&self->matrix.row[1], params->height);
    Sort(&min->x, &max->x);
    Sort(&min->y, &max->y);
    Sort(&min->z, &max->z);
    return 1;
}
