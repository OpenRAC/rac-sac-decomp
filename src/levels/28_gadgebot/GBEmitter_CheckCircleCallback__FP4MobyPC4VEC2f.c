/* GBEmitter_CheckCircleCallback__FP4MobyPC4VEC2f -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a circle on the ground touches one of the emitter's beams.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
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
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float charge;                   /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct EmitterState {
    char pad_00[0x14];
    Moby *targets[3];               /* 0x14 */
    struct Electric_Data *beams[3][3];  /* 0x20 */
    int targetCount;                /* 0x44 */
    unsigned int energyTarget;      /* 0x48 */
} EmitterState;

extern int GBEnergy_TestCircle__FPC4VEC2N20f(const VEC2 *direction, const VEC2 *origin,
                                             const VEC2 *center, float radius);

/* Position on the ground plane. */
static __inline__ void ToGround(VEC2 *out, const VEC3 *pos)
{
    out->x = pos->x;
    out->y = pos->z;
}

/* Offset between two positions on the ground plane. */
static __inline__ void SubtractGround(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

int GBEmitter_CheckCircleCallback__FP4MobyPC4VEC2f(Moby *self, const VEC2 *center, float radius)
{
    EmitterState *state = self->state;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        Moby *target = state->targets[i];

        if (target != 0) {
            VEC2 direction;
            VEC2 origin;

            SubtractGround(&direction, &target->matrix.pos, &self->matrix.pos);
            ToGround(&origin, &self->matrix.pos);
            if (GBEnergy_TestCircle__FPC4VEC2N20f(&direction, &origin, center, radius))
                return 1;
        }
    }
    return 0;
}
