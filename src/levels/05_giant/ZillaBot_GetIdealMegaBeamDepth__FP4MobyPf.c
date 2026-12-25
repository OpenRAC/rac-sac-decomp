/* ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how far the mega beam should reach, a little beyond the player, and stores
 * the plain distance to the player when asked for it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);

static __inline__ float DistanceXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

float ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf(Moby *self, float *distance)
{
    float d = DistanceXZ(&g_pActivePlayer->matrix.pos, &self->matrix.pos);

    if (distance != 0)
        *distance = d;
    return d + 3.0f;
}
