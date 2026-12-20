/* Update__17Lvl01TankLOSCheckf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the enemy moby of the line-of-sight check toward its navigation
 * target, using a fixed parameter block. The time step is unused.
 */

struct TankMoby {
    char pad_00[0x54];
    void *nav;                  /* 0x54 */
};

struct TankMid {
    char pad_00[0x10];
    struct TankMoby *moby;      /* 0x10 */
};

struct TankLOSCheck {
    char pad_00[0x4];
    struct TankMid *mid;        /* 0x04 */
};

extern char D_L01_002AC9C0[];
extern void Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(void *nav, struct TankMoby *moby, unsigned int flags, const void *params);

void Update__17Lvl01TankLOSCheckf(struct TankLOSCheck *self, float dt)
{
    struct TankMoby *moby = self->mid->moby;

    Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(moby->nav, moby, 0, D_L01_002AC9C0);
}
