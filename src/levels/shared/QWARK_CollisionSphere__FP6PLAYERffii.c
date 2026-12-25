/* QWARK_CollisionSphere__FP6PLAYERffii -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the sphere around the player as Qwark out of the world, puts him back at
 * its foot and settles his height, which snaps to the ground when he stands on it.
 * In level 23 one kind of moby damages him when the sphere touches it. The radius is
 * also stored as the w component of the sphere, which is never read.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x198];
    EasedValue easedHeight;                 /* 0x1D4 */
    VEC3 up;                                /* 0x1EC */
} PLAYER;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int G_levelId;
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC4 *out, VEC4 *point, VEC4 *normal, VEC4 *other, float *distance, CollSurfaceInfo *surface, const VEC4 *center, float radius, int flags, int b, int c, unsigned int d, int e);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source, int unused);
extern int QWARK_IsOnGround__FP6PLAYER(PLAYER *player);

static __inline__ void CopyVector(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVector(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Scale(VEC4 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void QWARK_CollisionSphere__FP6PLAYERffii(PLAYER *player, float offset, float radius, int flags, int b)
{
    VEC4 sphere;
    VEC4 along;
    VEC4 point;
    VEC4 normal;
    VEC4 other;
    CollSurfaceInfo surface;
    VEC4 before;
    VEC4 after;
    float distance;
    float heightBefore;
    float heightAfter;

    CopyVector(&sphere, &player->pos);
    Scale(&along, offset, &player->up);
    Add((VEC3 *)&sphere, (const VEC3 *)&sphere, &along);
    sphere.w = radius;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&sphere, &point, &normal, &other, &distance, &surface, &sphere, radius, flags, b, 0, 0, 1)) {
        if (G_levelId == 23 && surface.kind == 2 && surface.moby->type->id == 0x4B7DCA01) {
            SetVector(&before, normal.x, normal.y, normal.z, 0.0f);
            SetVector(&after, point.x, point.y, point.z, 1.0f);
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, 0.0f, 0, 1, &after, &before, surface.moby, 0);
        }
    }
    heightBefore = Dot(&player->pos, &player->up);
    Scale(&before, heightBefore, &player->up);
    heightAfter = Dot((const VEC3 *)&sphere, &player->up);
    Scale(&after, heightAfter, &player->up);
    Subtract(&player->pos, (const VEC3 *)&sphere, &after);
    if (!QWARK_IsOnGround__FP6PLAYER(player)) {
        Scale(&after, heightAfter - offset, &player->up);
        Add(&player->pos, &player->pos, &after);
    } else {
        float height = heightAfter - offset;

        if (heightBefore < height) {
            Scale(&after, height, &player->up);
            Add(&player->pos, &player->pos, &after);
            player->easedHeight.speed = 0.0f;
            player->easedHeight.target = player->easedHeight.value = player->pos.y;
        } else {
            Add(&player->pos, &player->pos, &before);
        }
    }
}
