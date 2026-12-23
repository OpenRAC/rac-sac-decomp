/* CanActivate__12A5GuardChase -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the target position and returns 1 when its squared distance from the
 * guard's anchor point is below the squared radius of the guard's volume.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct A5GuardAnchor {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
};

struct A5GuardOwner {
    char pad_00[0x10];
    struct A5GuardAnchor *anchor;   /* 0x10 */
};

struct A5GuardVolume {
    char pad_00[0x8];
    float radius;           /* 0x08 */
};

struct A5GuardChase {
    char pad_00[0x4];
    struct A5GuardOwner *owner;     /* 0x04 */
    char pad_08[0x14 - 0x08];
    struct A5GuardVolume *volume;   /* 0x14 */
};

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int CanActivate__12A5GuardChase(struct A5GuardChase *self)
{
    struct A5GuardAnchor *anchor = self->owner->anchor;
    VEC3 pos;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &pos);
    Subtract(&pos, &pos, &anchor->pos);
    return LengthSq(&pos) < self->volume->radius * self->volume->radius;
}
