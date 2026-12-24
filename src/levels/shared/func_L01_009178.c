/* func_L01_009178 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers a direction of a navigating object around the triggers its moby links to,
 * without asking for the optional distance result.
 */

typedef struct NavObject {
    char pad_00[0x18];
    void *moby;                     /* 0x18 */
} NavObject;

extern int NavUtil_AvoidTriggers__FP4MobyP4VEC4T1PC4VEC2PfT3(void *moby, void *direction, void *position,
                                                             const void *side, float *distance,
                                                             const void *heading);

int func_L01_009178(NavObject *self, void *direction, void *position, const void *side,
                    const void *heading)
{
    return NavUtil_AvoidTriggers__FP4MobyP4VEC4T1PC4VEC2PfT3(self->moby, direction, position, side, 0, heading);
}
