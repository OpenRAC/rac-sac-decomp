/* Update__9LedgeGrabf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the substate update and the substate change, then sets the flag at
 * offset 0x373 of the substate block that was current before the update.
 */

struct LedgeGrab;

struct LedgeGrabSubstates {
    unsigned char pad_000[0x373];
    unsigned char flag_373;             /* 0x373 */
};

struct LedgeGrabContext {
    unsigned char pad_00[0x10];
    struct LedgeGrabSubstates *substates; /* 0x10 */
};

struct LedgeGrab {
    unsigned char pad_00[0x4];
    struct LedgeGrabContext *context;   /* 0x04 */
};

extern void UpdateSubstates__9LedgeGrab(struct LedgeGrab *self, float dt);
extern void ChangeSubstates__9LedgeGrab(struct LedgeGrab *self);

void Update__9LedgeGrabf(struct LedgeGrab *self, float dt)
{
    struct LedgeGrabSubstates *substates = self->context->substates;

    UpdateSubstates__9LedgeGrab(self, dt);
    ChangeSubstates__9LedgeGrab(self);
    substates->flag_373 = 1;
}
