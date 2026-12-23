/* SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the point the guard should move to and makes it the navigation
 * target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct ExpatGuardState_Engaging {
    char pad_00[0x14];
    VEC4 navPoint;                          /* 0x14 */
} ExpatGuardState_Engaging;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ void CopyVec4(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(ExpatGuardState_Engaging *self, Moby *moby, Navigate *navigate, const VEC4 *point)
{
    CopyVec4(&self->navPoint, point);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, (const VEC3 *)&self->navPoint, 1);
}
