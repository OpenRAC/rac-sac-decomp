/* Begin__22ArenaAmoeboid_SpewBaby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims at the player's current position, then begins the fire-projectile
 * state this one is based on.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ArenaAmoeboid_SpewBaby {
    char pad_00[0x20];
    VEC3 targetPos;                         /* 0x20 */
} ArenaAmoeboid_SpewBaby;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Begin__19ArenaFireProjectile(ArenaAmoeboid_SpewBaby *self);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Begin__22ArenaAmoeboid_SpewBaby(ArenaAmoeboid_SpewBaby *self)
{
    CopyVec3(&self->targetPos, ENEMYTARGET_GetTargetPos__FUi(0));
    Begin__19ArenaFireProjectile(self);
}
