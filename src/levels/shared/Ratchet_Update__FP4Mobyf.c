/* Ratchet_Update__FP4Mobyf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While this Ratchet is the active player, blends the camera to its default
 * distance, height and look-up target.
 */

typedef struct RATCHET RATCHET;

typedef struct RatchetState {
    RATCHET *ratchet;           /* 0x00 */
} RatchetState;

typedef struct Moby {
    char pad_00[0x58];          /* 0x00 */
    RatchetState *state;        /* 0x58 */
} Moby;

extern RATCHET *g_pActivePlayer;

extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);

void Ratchet_Update__FP4Mobyf(Moby *moby, float dt)
{
    RatchetState *state = moby->state;

    if (g_pActivePlayer == state->ratchet) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(8.0f, 10, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 10, 1.0f, 2);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.55f, 10, 1.0f, 2);
    }
}
