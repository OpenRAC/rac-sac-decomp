/* CanActivate__22StaticMidge_ReturnHome -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The midge can go home when it is away from home, has no patrol curve and its alert
 * level is below two.
 */

typedef struct MidgeParams {
    char pad_00[0x3C];
    struct Curve *patrolCurve;      /* 0x3C */
} MidgeParams;

typedef struct MidgeVars {
    char pad_00[0x30];
    unsigned int alertLevel;        /* 0x30 */
    char pad_34[0x3BC];
    unsigned char awayFromHome;     /* 0x3F0 */
} MidgeVars;

typedef struct Moby {
    char pad_00[0x54];
    MidgeParams *params;            /* 0x54 */
    MidgeVars *state;               /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_ReturnHome {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_ReturnHome;

/* A boolean result, kept as the byte it is. */
typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

int CanActivate__22StaticMidge_ReturnHome(StaticMidge_ReturnHome *self)
{
    Moby *moby = self->context->moby;
    MidgeVars *vars = moby->state;
    MidgeParams *params = moby->params;
    unsigned int level = vars->alertLevel;
    Bool result;

    result.value = vars->awayFromHome && params->patrolCurve == 0 && level < 2;
    return result.value;
}
