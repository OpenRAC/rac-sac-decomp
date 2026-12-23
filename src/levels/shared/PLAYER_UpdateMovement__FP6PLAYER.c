/* PLAYER_UpdateMovement__FP6PLAYER -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the manual movement update with the stored direction and speed of the
 * player.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_048F48.c.
 */

typedef struct {
    char pad_00[0x134];
    float f_134;
} Obj;

extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(Obj *a0, void *a1, float a2);

void PLAYER_UpdateMovement__FP6PLAYER(Obj *a0)
{
    PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(a0, (char *)a0 + 0xF8, a0->f_134);
}
