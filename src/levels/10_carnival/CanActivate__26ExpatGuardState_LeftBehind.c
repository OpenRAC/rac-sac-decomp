/* CanActivate__26ExpatGuardState_LeftBehind -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the guard was left behind: not alerted, in mode 2 and with a
 * path to follow.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Navigate;
struct GuardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    struct Navigate *navigate;  /* 0x54 */
    struct GuardVars *vars;     /* 0x58 */
} Moby;

typedef struct GuardVars {
    char pad_00[0x3C];
    void *path;                 /* 0x3C */
    char pad_40[0x58];
    unsigned int alert;         /* 0x98 */
} GuardVars;

typedef struct StateOwner {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct ExpatGuardState_LeftBehind {
    int unk_00;
    StateOwner *owner;          /* 0x04 */
} ExpatGuardState_LeftBehind;

/* A C++ bool result. */
typedef struct Bool { unsigned char value; } Bool;

static __inline__ Bool IsLeftBehind(const Moby *moby, const GuardVars *vars)
{
    Bool result;

    result.value = vars->alert == 0 && moby->mode == 2 && vars->path != 0;
    return result;
}

int CanActivate__26ExpatGuardState_LeftBehind(ExpatGuardState_LeftBehind *self)
{
    Moby *moby = self->owner->moby;

    return IsLeftBehind(moby, moby->vars).value;
}
