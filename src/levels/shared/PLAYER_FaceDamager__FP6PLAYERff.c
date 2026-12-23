/* PLAYER_FaceDamager__FP6PLAYERff -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player toward whatever hurt him, keeping the heading on the
 * ground plane, and pushes him backwards once the animation is far enough.
 */

typedef struct Moby Moby;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4 __attribute__((aligned(16)));

typedef struct PLAYER {
    char pad_000[0xF8];
    VEC3 forward;           /* 0x0F8 */
    char pad_104[0x4];
    VEC3 targetForward;     /* 0x108 */
    char pad_114[0x20];
    float speed;            /* 0x134 */
    float targetSpeed;      /* 0x138 */
    char pad_13C[0x28];
    float forwardGain;      /* 0x164 */
    char pad_168[0x84];
    VEC3 up;                /* 0x1EC */
    char pad_1F8[0x68];
    Moby *moby;             /* 0x260 */
    char pad_264[0x18];
    VEC3 damageDir;         /* 0x27C */
} PLAYER;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *self);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *self, VEC4 *dir, float speed);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Removes the part of v that lies along the plane normal. */
static __inline__ void ProjectOnPlane(VEC3 *out, const VEC3 *v, const VEC3 *normal)
{
    VEC3 along;

    Scale(&along, normal, Dot(v, normal));
    Subtract(out, v, &along);
}

static __inline__ void Negate(VEC4 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void PLAYER_FaceDamager__FP6PLAYERff(PLAYER *self, float startTime, float speed)
{
    VEC4 dir;
    float time;

    dir.w = 1.0f;
    time = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
    ProjectOnPlane(&self->targetForward, &self->damageDir, &self->up);
    self->forwardGain = 1.0f;
    if (time < startTime) {
        self->targetSpeed = speed;
    } else {
        self->targetSpeed = 0.0f;
    }
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
    Negate(&dir, &self->forward);
    PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &dir, self->speed);
}
