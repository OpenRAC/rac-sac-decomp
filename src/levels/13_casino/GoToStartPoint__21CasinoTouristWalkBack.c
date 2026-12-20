/* GoToStartPoint__21CasinoTouristWalkBack -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Points the walker's navigation at its start position.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OnPlayerPossess__16GadgetBotInWheel.c.
 */

struct TouristWalkNav;

struct TouristWalkMid {
    char pad_00[0x54];
    struct TouristWalkNav *nav; /* 0x54 */
    char *base;                 /* 0x58 */
};

struct TouristWalkOwner {
    char pad_00[0x10];
    struct TouristWalkMid *mid; /* 0x10 */
};

struct TouristWalkState {
    char pad_00[0x4];
    struct TouristWalkOwner *owner; /* 0x4 */
};

extern void Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct TouristWalkNav *nav, const void *pos, int flag);

void GoToStartPoint__21CasinoTouristWalkBack(struct TouristWalkState *self)
{
    struct TouristWalkOwner *owner = self->owner;
    struct TouristWalkMid *mid = owner->mid;

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(mid->nav, mid->base + 0x17C, 0);
}
