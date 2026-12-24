/* EnemyVehicleTorpedo_UpdateMatrix__FP4MobyPC4VEC2f -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the torpedo above the floor and turns it along its heading, with the
 * floor's normal as its up axis. Returns whether it touched the floor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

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

typedef struct VEC2 {
    float x, y;
} VEC2;

extern const VEC3 D_L17_0022D5C8;

extern int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *group);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *forward, const VEC3 *up, const VEC3 *forwardHint, const VEC3 *rightHint);

static __inline__ void VecSet(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int EnemyVehicleTorpedo_UpdateMatrix__FP4MobyPC4VEC2f(Moby *self, const VEC2 *heading, float height)
{
    VEC3 normal = D_L17_0022D5C8;
    VEC3 forward;
    int onFloor;

    onFloor = VehicleSection_ClampToFloor__FP4VEC3fT0Pi(&self->pos, height, &normal, 0);
    VecSet(&forward, heading->x, 0.0f, heading->y);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&self->right, &self->forward, &normal, &forward, &self->right);
    VecCopy(&self->up, &normal);
    return onFloor;
}
