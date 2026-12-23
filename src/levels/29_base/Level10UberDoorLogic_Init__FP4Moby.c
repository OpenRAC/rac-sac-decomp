/* Level10UberDoorLogic_Init__FP4Moby -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the door logic has all the links it needs and prepares the box in
 * which Clank may not stand while the door closes, with its inverse matrix.
 */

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
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

struct Trigger;

typedef struct Level10UberDoorLogicParams {
    Moby *lockSwitch;               /* 0x00, closes the door once it is on */
    Moby *enemy;                    /* 0x04 */
    Moby *guns;                     /* 0x08 */
    Moby *gasTrap;                  /* 0x0C */
    const struct Trigger *lockArea; /* 0x10 */
    unsigned char watchTubeLeak;    /* 0x14 */
    char pad_15[3];
    const struct Trigger *area;     /* 0x18 */
    Moby *door;                     /* 0x1C */
    Moby *camera;                   /* 0x20, its place is where the camera goes */
} Level10UberDoorLogicParams;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

/* The box around the door, laid out like a trigger. */
typedef struct Level10UberDoorLogicState {
    char pad_00[4];
    MATRIX4 matrix;                 /* 0x04 */
    MATRIX4 inverse;                /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Level10UberDoorLogicState;

extern const VEC3 D_L29_002C0D78;   /* size of the box */

extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *direction, float amount)
{
    out->x += direction->x * amount;
    out->y += direction->y * amount;
    out->z += direction->z * amount;
}

static __inline__ void Scale(VEC4 *out, float scale)
{
    out->x = scale * out->x;
    out->y = scale * out->y;
    out->z = scale * out->z;
}

int Level10UberDoorLogic_Init__FP4Moby(Moby *self)
{
    Level10UberDoorLogicParams *params = self->params;
    Level10UberDoorLogicState *state = self->state;

    if (params->lockSwitch != 0 && params->enemy == 0)
        return 0;
    if (params->area != 0
        && (params->lockSwitch != 0 || params->gasTrap != 0 || params->lockArea != 0
            || params->watchTubeLeak)
        && params->door != 0) {
        CopyMatrix(&state->matrix, &params->door->matrix);
        AddScaled(&state->matrix.row[3], &params->door->matrix.row[0], -1.25f);
        state->shape = 0;
        Scale(&state->matrix.row[0], D_L29_002C0D78.x);
        Scale(&state->matrix.row[1], D_L29_002C0D78.y);
        Scale(&state->matrix.row[2], D_L29_002C0D78.z);
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&state->inverse, &state->matrix);
        self->timer = 0.0f;
        return 1;
    }
    return 0;
}
