/* MAGNABOOTS_CollisionSphere__FP7RATCHETff -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the player out of the world with a sphere placed along the gravity
 * axis; the sphere is larger while airborne.
 */

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct Animation {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} Animation;

typedef struct Moby {
    char pad_00[0x48];
    Animation *anim;                        /* 0x48 */
} Moby;

typedef struct RATCHET {
    VEC4 right;                             /* 0x000 */
    VEC4 up;                                /* 0x010 */
    VEC4 forward;                           /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_040[0x6C];
    float velocity[4];                      /* 0x0AC */
    char pad_0BC[0x130];
    float gravity[4];                       /* 0x1EC */
    float groundNormal[4];                  /* 0x1FC */
    char pad_20C[0x54];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xE0];
    int unk_344;                            /* 0x344 */
    char pad_348[0x29];
    unsigned char hasWeapon;                /* 0x371 */
    char pad_372[0x01];
    unsigned char unk_373;                  /* 0x373 */
    char pad_374[0x40];
    Moby *weapon;                           /* 0x3B4 */
    char pad_3B8[0x04];
    int animation;                          /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short state;                   /* 0xAB6 */
    char pad_AB8[0x02];
    unsigned short substate;                /* 0xABA */
    char pad_ABC[0x24];
    int unk_AE0;                            /* 0xAE0 */
    char pad_AE4[0x24];
    int airborne;                           /* 0xB08 */
    char pad_B0C[0x1C4];
    float jumpVelocity[4];                  /* 0xCD0 */
    unsigned int nextSubstate;              /* 0xCE0 */
} RATCHET;

typedef struct CollSurfaceInfo {
    VEC4 normal;                            /* 0x00 */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC4 *out, VEC4 *hit, VEC4 *normal, VEC4 *push, float *distance, CollSurfaceInfo *info, const VEC4 *centre, float radius, int flags, int a, int b, unsigned int c, unsigned char d);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale3(float *out, const float *in, float scale)
{
    out[0] = scale * in[0];
    out[1] = scale * in[1];
    out[2] = scale * in[2];
}

static __inline__ void Add3(float *out, const float *in)
{
    out[0] = out[0] + in[0];
    out[1] = out[1] + in[1];
    out[2] = out[2] + in[2];
}

static __inline__ void Sub3(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Pushes a sphere of the given radius out of the world. */
static __inline__ void PushOutOfWorld(VEC4 *sphere, float radius)
{
    VEC4 hit;
    VEC4 normal;
    VEC4 push;
    CollSurfaceInfo info;
    float distance;

    MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(sphere, &hit, &normal, &push, &distance, &info, sphere, radius, 0x68, 0, 0, 0, 1);
}

void MAGNABOOTS_CollisionSphere__FP7RATCHETff(RATCHET *self, float offset, float radius)
{
    VEC4 sphere;
    VEC4 shift;

    Copy3(&sphere, &self->pos);
    Scale3(&shift.x, self->gravity, offset);
    Add3(&sphere.x, &shift.x);
    sphere.w = radius;
    if (self->airborne != 0) sphere.w += 0.2f;
    PushOutOfWorld(&sphere, sphere.w);
    Sub3(&self->pos, &sphere, &shift);
}
