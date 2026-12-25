/* GetFirePos__17FireProjectileLOSP4VEC3 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the world position the projectile leaves from: the fixed point of the
 * configuration when the animation flag of the moby is set, the tracked bone point otherwise.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];                     /* 0x00 */
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
    char pad_40[0x8];
    struct MobySub *sub;                    /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct MobySub {
    char pad_00[0x18];
    unsigned short flags;                   /* 0x18 */
} MobySub;

typedef struct FireProjectileLOSConfig {
    int unk_00;                             /* 0x00 */
    int fireAnim;                           /* 0x04 */
    char pad_08[0xC];
    VEC3 localFirePos;                      /* 0x14 */
    int cooldown;                           /* 0x20 */
    VEC3 boneFirePos;                       /* 0x24 */
    unsigned int bone;                      /* 0x30 */
    float minDistance;                      /* 0x34 */
    float turnSpring[2];                    /* 0x38 */
} FireProjectileLOSConfig;

typedef struct FireProjectileLOSData {
    unsigned char anim;                     /* 0x00 */
    VEC3 firePos;                           /* 0x04 */
    float turnVelocity;                     /* 0x10 */
    float turnAngle;                        /* 0x14 */
} FireProjectileLOSData;

typedef struct StateMachine {
    int unk_00;                             /* 0x00 */
    struct FireProjectileLOS *current;      /* 0x04 */
    int unk_08;                             /* 0x08 */
    FireProjectileLOSData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct FireProjectileLOS {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtable;                     /* 0x08 */
    const FireProjectileLOSConfig *config;  /* 0x0C */
    int unk_10;                             /* 0x10 */
    int lastFireFrame;                      /* 0x14 */
} FireProjectileLOS;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GetFirePos__17FireProjectileLOSP4VEC3(FireProjectileLOS *self, VEC3 *out)
{
    Moby *moby = self->machine->moby;
    const FireProjectileLOSConfig *config = self->config;

    if (moby->sub->flags & 1)
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(out, moby, &config->localFirePos);
    else
        CopyVec3(out, &self->machine->data->firePos);
}
