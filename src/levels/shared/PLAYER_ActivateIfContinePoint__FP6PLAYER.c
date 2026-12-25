/* PLAYER_ActivateIfContinePoint__FP6PLAYER -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates a player at level start: at once when the level has no continue
 * point and nobody is active yet, or at the continue point when that one
 * belongs to the player's moby. Then refreshes the hero's skin.
 */

typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) MATRIX4;

typedef struct {
    char pad_00[0x5C];
    unsigned int id;            /* 0x5C */
} Moby;

typedef struct {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct {
    PLAYER *player;             /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;

extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *id, unsigned char *flag);
extern void PLAYER_Activate__FP6PLAYER(PLAYER *self);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *self, const MATRIX4 *matrix);
extern void HEROSKIN_SwapGeomDef__Fv(void);

void PLAYER_ActivateIfContinePoint__FP6PLAYER(PLAYER *self)
{
    MATRIX4 matrix;
    unsigned int id = 0;

    if (!LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, &id, 0) && g_pActivePlayer.player == 0) {
        PLAYER_Activate__FP6PLAYER(self);
    }
    if (self->moby->id == id) {
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(self, &matrix);
        PLAYER_Activate__FP6PLAYER(self);
    }
    if (g_pActivePlayer.player != 0) {
        HEROSKIN_SwapGeomDef__Fv();
    }
}
