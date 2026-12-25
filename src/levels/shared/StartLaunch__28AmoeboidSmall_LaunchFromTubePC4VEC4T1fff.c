/* StartLaunch__28AmoeboidSmall_LaunchFromTubePC4VEC4T1fff -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches the small amoeboid out of its tube: faces it along the flattened
 * direction, places it at the start and gives it a slightly random velocity.
 *
 * Adapted from rac-sac-decomp src/levels/shared/StartLaunch__23Tyranoid_LaunchFromTubePC4VEC4T1fff.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 left;    /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} Moby;

typedef struct LaunchData {
    VEC4 velocity; /* 0x00 */
    float unk_10;  /* 0x10 */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *launch; /* 0x0C */
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_LaunchFromTube {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} AmoeboidSmall_LaunchFromTube;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern int rand(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ unsigned char NormalizeFlat(VEC4 *v)
{
    float lenSq = v->x * v->x + v->z * v->z;
    float inv;

    if (lenSq < 9.53674316e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(lenSq);
    v->x = inv * v->x;
    v->z = inv * v->z;
    return 1;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void BuildBasis(Moby *moby, const VEC4 *up)
{
    Copy4(&moby->up, up);
    Cross(&moby->left, &G_UpVector, (const VEC3 *)&moby->up);
    moby->left.w = 0.0f;
    Normalize(&moby->left);
    Cross(&moby->forward, (const VEC3 *)&moby->up, (const VEC3 *)&moby->left);
    moby->forward.w = 0.0f;
}

static __inline__ void SetPosition(VEC4 *out, const VEC4 *pos)
{
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

void StartLaunch__28AmoeboidSmall_LaunchFromTubePC4VEC4T1fff(AmoeboidSmall_LaunchFromTube *self, const VEC4 *pos,
                                                        const VEC4 *dir, float speed, float lift, float gravity)
{
    Moby *moby = self->machine->moby;
    LaunchData *launch = self->machine->launch;
    VEC4 facing;
    float scale;

    launch->velocity.x = dir->x;
    launch->velocity.y = 0.0f;
    launch->velocity.z = dir->z;
    if (!NormalizeFlat(&launch->velocity)) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    facing.x = launch->velocity.x;
    facing.y = launch->velocity.y;
    facing.z = launch->velocity.z;
    facing.w = 1.0f;
    BuildBasis(moby, &facing);
    SetPosition(&moby->pos, pos);
    moby->pos.y += 0.2f;

    scale = RandRange(0.95f, 1.05f);
    launch->velocity.x *= scale * speed;
    launch->velocity.z *= scale * speed;
    launch->velocity.y = scale * lift;
    launch->velocity.w = 0.0f;
    launch->unk_10 = gravity;
}
