/* CactusPirate_KnockbackRestrictFunc__FPvP4MobyPC4VEC3P13KnockbackData -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a pirate that is knocked back beyond the edge on the navigation mesh and
 * above a minimum height.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct KnockbackData KnockbackData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;                 /* 0x54 */
} Moby;

extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos,
                                                          unsigned char *moved,
                                                          unsigned int flags);

void CactusPirate_KnockbackRestrictFunc__FPvP4MobyPC4VEC3P13KnockbackData(
    void *context, Moby *moby, const VEC3 *velocity, KnockbackData *knockback)
{
    const Navigate *navigate = moby->navigate;

    if (moby->pos.z <= -29.5f) {
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &moby->pos, 0, 0);
        if (moby->pos.y < 5.0f) {
            moby->pos.y = 5.0f;
        }
    }
}
