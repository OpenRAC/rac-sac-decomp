/* CanActivate__14BasicKnockback -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the knockback can start: its owner must not be blocking it
 * and the knockback itself must be valid.
 */

/* The one-byte boolean result. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct BasicKnockbackOwner {
    char pad_00[0x30];
    unsigned char blocked;      /* 0x30 */
} BasicKnockbackOwner;

typedef struct BasicKnockback {
    char pad_00[0xC];
    BasicKnockbackOwner *owner; /* 0xC */
} BasicKnockback;

extern int IsValid__14BasicKnockback(BasicKnockback *self);

unsigned char CanActivate__14BasicKnockback(BasicKnockback *self)
{
    Bool result;

    result.value = 0;
    if (!self->owner->blocked) {
        result.value = IsValid__14BasicKnockback(self) != 0;
    }
    return result.value;
}
