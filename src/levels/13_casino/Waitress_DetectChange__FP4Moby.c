/* Waitress_DetectChange__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports a change when the target is within four units and within 45
 * degrees of the up axis, and either the player is changing into a disguise
 * or the waitress is the holo-monocle mark.
 */

typedef struct {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct {
    char pad_00[0x20];
    VEC3 up;            /* 0x20 */
    char pad_2C[0x30 - 0x2C];
    VEC3 pos;           /* 0x30 */
} Moby;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int CLANK_IsChangingIntoDisguise__FP6PLAYER(PLAYER *player);
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *self);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Normalizes v, or takes the fallback when v is too short; returns the length. */
static __inline__ float NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = Dot(v, v);
    float length;
    float scale;

    if (lengthSquared < 1.0f / 1048576.0f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return length;
}

int Waitress_DetectChange__FP4Moby(Moby *self)
{
    VEC3 toTarget;
    float distance;
    int changed;

    Subtract(&toTarget, ENEMYTARGET_GetTargetPos__FUi(0), &self->pos);
    distance = NormalizeOr(&toTarget, &self->up);
    changed = 0;
    if (Dot(&toTarget, &self->up) > 0.707106769f && distance < 4.0f) {
        if (CLANK_IsChangingIntoDisguise__FP6PLAYER(g_pActivePlayer) || HoloMonocleMark_AmITheMark__FP4Moby(self))
            changed = 1;
    }
    return changed;
}
