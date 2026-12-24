/* EnemyVehicleTorpedo_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a new torpedo in its first mode at its small starting scale.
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

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void ScaleMoby(Moby *self, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)self, scale, scale, scale);
}

int EnemyVehicleTorpedo_Init__FP4Moby(Moby *self)
{
    TorpedoState *state = self->state;

    self->mode = 0;
    state->scale = 0.2f;
    state->unk_48 = 0;
    ScaleMoby(self, 0.2f);
    return 1;
}
