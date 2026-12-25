/* ClankVehicleHover_UpdateJump__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When a jump button is pressed and the first jump flag is clear, sets that flag and the
 * byte that the common vehicle tests before it starts a jump. Then runs the jump update
 * of the common vehicle and clears the flag again when the byte is still set.
 */

typedef struct VehicleVars {
    char pad_00[0x1E];
    unsigned char field_1E;         /* 0x1E */
    char pad_1F[0xD9];
    int jumpFlags;                  /* 0xF8 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x58];
    VehicleVars *vars;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x98];
    int buttons;                    /* 0x98 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;

extern void ClankVehicle_UpdateJump__FP4Moby(Moby *moby);

void ClankVehicleHover_UpdateJump__FP4Moby(Moby *moby)
{
    VehicleVars *vars = moby->vars;
    PLAYER *player = g_pActivePlayer;

    if (!(vars->jumpFlags & 1)) {
        if ((player->buttons & 0x80) || (pGV->field_42 != 0 && (player->buttons & 0x100))) {
            vars->jumpFlags |= 1;
            vars->field_1E = 1;
        }
    }
    ClankVehicle_UpdateJump__FP4Moby(moby);
    if (vars->field_1E)
        vars->jumpFlags &= ~1;
}
