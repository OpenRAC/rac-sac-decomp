/* GetDesiredState__25HenchbotHighStakes_Plaque -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the plaque's helper object whether its test passes, offsetting the
 * plaque pointer by the helper's base offset. If the test fails, the desired
 * state comes from the state machine's default; otherwise from the follow-path
 * state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ENEMYSHARED_PostAnimCallback__FP4Moby.c.
 */

struct HenchbotHighStakes_Plaque;

struct PlaqueHelper {
    char pad_00[0x10];
    short base_10;                                 /* 0x10 */
    char pad_12[2];
    int (*test_14)(char *self);                    /* 0x14 */
};

struct PlaqueSelf {
    char pad_00[4];
    void *machine_04;                              /* 0x04 */
    struct PlaqueHelper *helper_08;                /* 0x08 */
};

extern int GetDesiredStateDefault__12StateMachine(void *machine);
extern int GetDesiredState__18HenchbotFollowPath(void *self);

int GetDesiredState__25HenchbotHighStakes_Plaque(struct HenchbotHighStakes_Plaque *self)
{
    struct PlaqueSelf *s = (struct PlaqueSelf *)self;
    struct PlaqueHelper *helper = s->helper_08;

    if (helper->test_14((char *)self + helper->base_10) != 0)
        return GetDesiredState__18HenchbotFollowPath(self);
    return GetDesiredStateDefault__12StateMachine(s->machine_04);
}
