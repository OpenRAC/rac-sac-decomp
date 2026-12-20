/* IKLEG_EnableManipulators__FP11IKLEG_Stateb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enables or disables the three leg manipulators; disabling is refused
 * (returning false) while either leg angle is still noticeably positive.
 */

typedef struct IKLEG_Manipulator {
    unsigned char enabled;      /* 0x00 */
    char pad_01[0x33];
} IKLEG_Manipulator;

typedef struct IKLEG_State {
    char pad_00[0x58];
    float angle;                /* 0x58 */
    char pad_5C[0x28];
    float footAngle;            /* 0x84 */
    char pad_88[0x68];
    IKLEG_Manipulator hip;      /* 0xF0 */
    IKLEG_Manipulator knee;     /* 0x124 */
    IKLEG_Manipulator ankle;    /* 0x158 */
} IKLEG_State;

int IKLEG_EnableManipulators__FP11IKLEG_Stateb(IKLEG_State *self, int enable)
{
    if (!enable) {
        if (self->angle > 0.0001f || self->footAngle > 0.0001f)
            return 0;
    }
    self->ankle.enabled = enable;
    self->knee.enabled = enable;
    self->hip.enabled = enable;
    return 1;
}
