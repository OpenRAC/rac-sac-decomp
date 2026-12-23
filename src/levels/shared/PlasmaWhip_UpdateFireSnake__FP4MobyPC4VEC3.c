/* PlasmaWhip_UpdateFireSnake__FP4MobyPC4VEC3 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * With the fire mod installed, spawns the fire snake while the whip burns and
 * fades it once its time has run out.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct Moby {
    char pad_00[0x58];
    void *state; /* 0x58 */
    char pad_5C[0x14];
    float snakeTime; /* 0x70 */
} Moby;

typedef struct PlasmaWhipState {
    PLAYER *player; /* 0x000 */
    unsigned int unk_04_0 : 3;
    unsigned int burning : 1; /* 0x004 */
    unsigned int unk_04_4 : 28;
    char pad_008[0x60];
    VEC3 tip; /* 0x068 */
    char pad_074[0x4C0];
    Moby *fireSnake; /* 0x534 */
} PlasmaWhipState;

extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern Moby *FireSnake_Spawn__FP6PLAYERPC4VEC3T1(PLAYER *player, const VEC3 *from, const VEC3 *to);
extern void FireSnake_Fade__FP4Moby(Moby *moby);

void PlasmaWhip_UpdateFireSnake__FP4MobyPC4VEC3(Moby *moby, const VEC3 *target)
{
    if (GADGET_IsModInstalled__FUiUi(7, 0x11)) {
        PlasmaWhipState *state = (PlasmaWhipState *)moby->state;

        if (state->burning) {
            moby->snakeTime = 300.0f;
            if (state->fireSnake == 0) {
                state->fireSnake = FireSnake_Spawn__FP6PLAYERPC4VEC3T1(state->player, &state->tip, target);
            }
        } else if (state->fireSnake != 0) {
            moby->snakeTime -= 1.0f;
            if (moby->snakeTime <= 0.0f) {
                FireSnake_Fade__FP4Moby(state->fireSnake);
                state->fireSnake = 0;
            }
        }
    }
}
