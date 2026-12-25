/* PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the death of the player: resets the bolt multiplier, runs the death handler
 * of the player, records where it died, forgets a help text on screen and asks for a
 * restart of the level.
 */

typedef struct PLAYER PLAYER;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x1C];
    void (*died)(PLAYER *player); /* 0x1C */
} PLR_VTABLE;

struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0xB8];
    VEC4 direction; /* 0x0F8 */
    char pad_108[0x46C];
    const PLR_VTABLE *vtable; /* 0x574 */
};

extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void GLOBALVARS_RecordPlayerDeathPosition__FP7MATRIX4P4VEC4s(MATRIX4 *matrix, VEC4 *direction, short index);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_ForgetCurrentHelpWasShown__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);

void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *self)
{
    GLOBALVARS_ResetBoltMultiplier__Fv();
    if (self->vtable->died != 0) {
        self->vtable->died(self);
    }
    GLOBALVARS_RecordPlayerDeathPosition__FP7MATRIX4P4VEC4s(&self->matrix, &self->direction, 0);
    if (HUDHELP_IsHelpShowing__Fv()) {
        HUDHELP_ForgetCurrentHelpWasShown__Fv();
    }
    LEVEL_RequestRestart__Fv();
}
