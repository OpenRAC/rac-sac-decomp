/* Timestep__23AlertMoveToValidFirePosf -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the move-to-valid-fire-position step only when the attached
 * state has type 3.
 */

struct AlertStateType {
    unsigned char pad00[0x10];
    int type;                   /* 0x10 */
};

struct AlertStateRef {
    struct AlertStateType *state;       /* 0x00 */
};

struct AlertMoveToValidFirePos {
    unsigned char pad00[0x28];
    struct AlertStateRef *ref;  /* 0x28 */
};

extern void Timestep__18MoveToValidFirePosf(void *self, float dt);

void Timestep__23AlertMoveToValidFirePosf(struct AlertMoveToValidFirePos *self, float dt)
{
    if (self->ref->state->type == 3)
        Timestep__18MoveToValidFirePosf(self, dt);
}
