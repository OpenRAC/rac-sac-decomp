/* EnemyVehicleTorpedo_WaterEffects__FP4MobyP4VEC3 -- 480 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the torpedo's spray and trail from the distance it moved since its
 * previous position. The game copies the matrix's forward row onto itself when
 * it finishes the matrix, and so does this source.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TorpedoState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    int spray;                  /* 0x0C */
    char trail[0x20];           /* 0x10 */
    unsigned char homing;       /* 0x30 */
    char pad_31[3];
    VEC3 offset;                /* 0x34 */
    float fallSpeed;            /* 0x40 */
    float scale;                /* 0x44 */
    int unk_48;                 /* 0x48 */
    unsigned int sound;         /* 0x4C */
    unsigned char dodged;       /* 0x50 */
} TorpedoState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    TorpedoState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

static __inline__ void VecCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

extern char D_L17_001FA460[];
extern VEC3 D_L17_0022F848;
extern char D_L17_0022F868[];

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *rightHint);
extern void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(void *spray, const MATRIX4 *matrix, const VEC3 *velocity, float speed, const VEC3 *offset, const void *config);
extern void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(void *trail, const VEC3 *pos, const VEC3 *up, const VEC3 *forward, const void *config, float strength, int stopped);

static __inline__ VEC3 *Row(MATRIX4 *m, int index)
{
    return (VEC3 *)&m->row[index];
}

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VecScale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float length = in->x * in->x + in->y * in->y + in->z * in->z;

    if (length < 9.53674316e-07f) {
        VecCopy(out, fallback);
    } else {
        length = sqrtf(length);
        VecScale(out, in, 1.0f / length);
    }
}

static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *forward, const VEC3 *up, const VEC3 *right)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22((VEC3 *)&m->row[0], (VEC3 *)&m->row[1], forward, up, right);
}

static __inline__ void FinishMatrix(MATRIX4 *m, const VEC3 *forward, const VEC3 *pos)
{
    VecCopy((VEC3 *)&m->row[2], forward);
    VecCopy((VEC3 *)&m->row[3], pos);
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

void EnemyVehicleTorpedo_WaterEffects__FP4MobyP4VEC3(Moby *self, VEC3 *previous)
{
    TorpedoState *state = self->state;
    VEC3 velocity;
    MATRIX4 matrix;

    VecSub(&velocity, &self->pos, previous);
    NormalizeOr((VEC3 *)&matrix.row[2], &velocity, &self->forward);
    LookAlong(&matrix, Row(&matrix, 2), &self->up, &self->right);
    FinishMatrix(&matrix, Row(&matrix, 2), previous);
    BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&state->spray, &matrix, &velocity, 44.0f * 0.44704f * (1.0f / 25.0f), &D_L17_0022F848, D_L17_001FA460);
    BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(state->trail, &self->pos, &self->up, &self->forward, D_L17_0022F868, 1.0f, 0);
}
