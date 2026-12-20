/* Begin__26ExpatGuardState_Suspicious -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the guard's mode byte to 4 when it is below 2, then changes to
 * the suspicious substate 4.
 */

struct ExpatSuspiciousBody {
    unsigned char pad_00[0x45];
    unsigned char mode_45;      /* 0x45 */
};

struct ExpatSuspiciousMachine {
    unsigned char pad_00[0x10];
    struct ExpatSuspiciousBody *body;   /* 0x10 */
};

struct ExpatSuspiciousState {
    unsigned char pad_00[0x4];
    struct ExpatSuspiciousMachine *machine;     /* 0x04 */
};

extern void ChangeSubstate__26ExpatGuardState_SuspiciousUi(struct ExpatSuspiciousState *state,
                                                           unsigned int substate);

void Begin__26ExpatGuardState_Suspicious(struct ExpatSuspiciousState *self)
{
    struct ExpatSuspiciousBody *body;

    body = self->machine->body;
    if (body->mode_45 < 2)
        body->mode_45 = 4;
    ChangeSubstate__26ExpatGuardState_SuspiciousUi(self, 4);
}
