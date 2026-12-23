/* IKLEG_AreManipulatorsEnabled__FP11IKLEG_State -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the ankle, knee and hip manipulators of the leg are all
 * enabled.
 */

typedef struct IKLEG_Manipulator {
    unsigned char enabled;      /* 0x00 */
    char pad_01[0x33];
} IKLEG_Manipulator;

typedef struct IKLEG_State {
    char pad_00[0xF0];
    IKLEG_Manipulator hip;      /* 0xF0 */
    IKLEG_Manipulator knee;     /* 0x124 */
    IKLEG_Manipulator ankle;    /* 0x158 */
} IKLEG_State;

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool AllEnabled(const IKLEG_State *self)
{
    Bool enabled;

    enabled.value = self->ankle.enabled && self->knee.enabled && self->hip.enabled;
    return enabled;
}

int IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(IKLEG_State *self)
{
    return AllEnabled(self).value;
}
