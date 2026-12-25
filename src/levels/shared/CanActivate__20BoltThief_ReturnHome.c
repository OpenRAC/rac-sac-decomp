/* CanActivate__20BoltThief_ReturnHome -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the thief may go home: a flag of its variables is set and one
 * of their counters is below two.
 */

typedef struct BoltThiefVars {
    char pad_00[0x54];
    unsigned int unk_54;        /* 0x54 */
    char pad_58[0x70];
    unsigned char returnHome;   /* 0xC8 */
} BoltThiefVars;

typedef struct Moby {
    char pad_00[0x58];
    BoltThiefVars *vars;        /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct BoltThief_ReturnHome {
    int unk_00;
    StateContext *context;      /* 0x04 */
} BoltThief_ReturnHome;

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsBelow(unsigned int value, unsigned int limit)
{
    Bool below;

    below.value = value < limit;
    return below;
}

int CanActivate__20BoltThief_ReturnHome(BoltThief_ReturnHome *self)
{
    StateContext *context = self->context;
    Bool result = { 0 };
    BoltThiefVars *vars = context->moby->vars;
    unsigned int count = vars->unk_54;

    if (vars->returnHome)
        result = IsBelow(count, 2);
    return result.value;
}
