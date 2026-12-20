/* Update__10ClankPunchf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base Punch update, then the on-ground update for the Clank
 * object that the punch holder points to (read before the base update).
 *
 * Adapted from rac-sac-decomp src/levels/shared/Update__14ClankSuperKickf.c
 * (same base-update call pattern and holder layout).
 */

typedef struct ClankPunch ClankPunch;
typedef struct ClankPunchHolder ClankPunchHolder;

struct ClankPunchHolder {
    char pad_00[0x10];
    void *f_10;                 /* Clank object */
};

struct ClankPunch {
    char pad_00[4];
    ClankPunchHolder *f_04;
};

extern void Update__5Punchf(ClankPunch *self, float dt);
extern void CLANK_UpdateOnGround__FP5CLANK(void *clank);

void Update__10ClankPunchf(ClankPunch *self, float dt)
{
    ClankPunchHolder *holder = self->f_04;
    void *clank = holder->f_10;

    Update__5Punchf(self, dt);
    CLANK_UpdateOnGround__FP5CLANK(clank);
}
