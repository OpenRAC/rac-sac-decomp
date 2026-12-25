/* Update__15HBA_GoToInitPosf -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the henchbot has no target, steers it to the moby kept in its
 * navigation data, or without one to the place where the level first put it,
 * and runs the go-to-target update. The result of setting the target is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x40];
    Moby *field_40;             /* 0x40 */
} Navigate;

typedef struct BotVars {
    char pad_000[0x11C];
    Moby *target;               /* 0x11C */
} BotVars;

typedef struct MATRIX4 {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} MATRIX4;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_3C[0x54 - 0x3C];
    Navigate *navigate;         /* 0x54 */
    BotVars *vars;              /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct HBA_GoToInitPos {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} HBA_GoToInitPos;

extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void Update__18HenchbotGoToTargetf(HBA_GoToInitPos *self, float dt);

void Update__15HBA_GoToInitPosf(HBA_GoToInitPos *self, float dt)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;

    if (moby->vars->target == 0) {
        const VEC3 *pos;

        if (navigate->field_40 != 0) {
            pos = &navigate->field_40->matrix.pos;
        } else {
            pos = &LEVEL_GetBackupMobyMatrix__FPC4Moby(moby)->pos;
        }
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, pos, 1);
        Update__18HenchbotGoToTargetf(self, dt);
    }
}
