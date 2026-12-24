/* CanActivate__14AlertDefensive -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the state when the threat level is 1 and an object is set.
 */

struct Moby;

typedef struct AlertData {
    char pad_00[0x10];
    int threatLevel; /* 0x10 */
} AlertData;

typedef struct AlertBehaviorData {
    AlertData *alert; /* 0x00 */
} AlertBehaviorData;

typedef struct AlertDefensive {
    char pad_00[0x10];
    AlertBehaviorData *data; /* 0x10 */
    void *navigate; /* 0x14 */
    struct Moby *moby; /* 0x18 */
} AlertDefensive;

typedef struct Bool {
    unsigned char value;
} Bool;

/* Whether an object is set. */
static __inline__ Bool HasMoby(const AlertDefensive *self)
{
    Bool result;

    result.value = self->moby != 0;
    return result;
}

int CanActivate__14AlertDefensive(AlertDefensive *self)
{
    Bool result;

    result.value = 0;
    if (self->data->alert->threatLevel == 1) {
        result = HasMoby(self);
    }
    return result.value;
}
