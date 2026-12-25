/* Begin__18SentryTurret02Wait -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches off the sirens of the turret, then begins the base play animation.
 */

#define NUM_SIRENS 6

typedef struct SentryTurret02Params {
    void *trigger;              /* 0x00 */
    struct Moby *moby_04;       /* 0x04 */
    struct Moby *sirens[NUM_SIRENS]; /* 0x08 */
} SentryTurret02Params;

typedef struct Moby {
    char pad_00[0x54];
    SentryTurret02Params *params; /* 0x54 */
} Moby;

typedef struct Machine {
    char pad_00[0x10];
    struct Moby *moby;          /* 0x10 */
} Machine;

typedef struct SentryTurret02Wait {
    int unk_00;
    Machine *machine;           /* 0x04 */
    char pad_08[0xC];
    void *nextState;            /* 0x14 */
} SentryTurret02Wait;

extern void Siren_Deactivate__FP4Moby(struct Moby *moby);
extern void Begin__13BasicPlayAnim(void *self);

void Begin__18SentryTurret02Wait(SentryTurret02Wait *self)
{
    SentryTurret02Params *params = self->machine->moby->params;
    int i;

    for (i = 0; i < NUM_SIRENS; i++) {
        if (params->sirens[i] != 0)
            Siren_Deactivate__FP4Moby(params->sirens[i]);
    }
    Begin__13BasicPlayAnim(self);
}
