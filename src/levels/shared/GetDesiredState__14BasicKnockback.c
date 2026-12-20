/* GetDesiredState__14BasicKnockback -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the knockback as its own desired state while its owner flag is set
 * and the knockback is still valid; otherwise defers to the default state.
 */

struct BasicKnockbackOwner {
    unsigned char pad00[0x30];
    unsigned char flag30;           /* 0x30 */
};

struct BasicKnockback {
    unsigned char pad00[0x4];
    void *target;                   /* 0x04 */
    unsigned char pad08[0x4];
    struct BasicKnockbackOwner *owner;  /* 0x0C */
};

extern int IsValid__14BasicKnockback(struct BasicKnockback *self);
extern void *GetDesiredStateDefault__12StateMachine(void *target);

void *GetDesiredState__14BasicKnockback(struct BasicKnockback *self)
{
    if (self->owner->flag30 != 0) {
        if (IsValid__14BasicKnockback(self) != 0)
            return self;
    }
    return GetDesiredStateDefault__12StateMachine(self->target);
}
