/* ClankShip_UpdateLeaveGround__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Raises the ship a little every frame until it reaches the height of its first
 * path point; returns whether it got there.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct PathCurve {
    int unk_00;                     /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} PathCurve;

typedef struct ClankShipParams {
    char pad_00[8];
    PathCurve *path;                /* 0x08 */
} ClankShipParams;

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *point)
{
    out->x = point->x;
    out->y = point->y;
    out->z = point->z;
}

int ClankShip_UpdateLeaveGround__FP4Moby(Moby *self)
{
    ClankShipParams *params = self->params;
    int done = 0;
    VEC3 target;

    CopyPoint(&target, &params->path->points[0]);
    if (self->pos.y > target.y) {
        self->pos.y = target.y;
        done = 1;
    } else {
        self->pos.y += 6.0f * (1.0f / 50.0f);
    }
    return done;
}
