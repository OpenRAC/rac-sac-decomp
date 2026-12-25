/* ContinuePoint_Update__FP4Mobyf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates the continue point once the target enters its trigger or something
 * else has requested it, and notes that the level has a continue point while the
 * player is in state 1.
 */

typedef struct ContinuePointParams {
    const struct Trigger *trigger; /* 0x00 */
    char pad_04[0x4];
    unsigned char index; /* 0x08 */
    unsigned char once; /* 0x09 */
} ContinuePointParams;

typedef struct ContinuePointState {
    int mark; /* 0x00 */
    unsigned char activated; /* 0x04 */
    unsigned char disabled; /* 0x05 */
} ContinuePointState;

typedef struct Moby {
    char pad_00[0x40];
    struct MobyType *type; /* 0x40 */
    char pad_44[0x10];
    ContinuePointParams *params; /* 0x54 */
    ContinuePointState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct PlayerState {
    char pad_00[0x44];
    int id; /* 0x44 */
} PlayerState;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerState *state; /* 0x574 */
} PLAYER;

extern Moby *D_L01_0026B608;
extern PLAYER *g_pActivePlayer;
extern unsigned char G_bLevelHasCP;

extern const struct VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const struct VEC3 *point);
extern void ContinuePoint_SetActive__FP4Moby(Moby *moby);

void ContinuePoint_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (D_L01_0026B608 != moby) {
        ContinuePointState *state = moby->state;
        ContinuePointParams *params = moby->params;

        if (!state->disabled && (!state->activated || !params->once)) {
            if (params->trigger != 0) {
                const struct VEC3 *target = GAMETARGET_GetTargetPos__Fv();

                if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, target)) {
                    moby->flags |= 0x200000;
                }
            }
            if (moby->flags & 0x200000) {
                ContinuePoint_SetActive__FP4Moby(moby);
            }
            if (g_pActivePlayer->state->id == 1) {
                G_bLevelHasCP = 1;
            }
        }
    }
}
