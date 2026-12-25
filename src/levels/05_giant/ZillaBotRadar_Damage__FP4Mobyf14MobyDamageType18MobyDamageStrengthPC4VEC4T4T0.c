/* ZillaBotRadar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts turning the radar towards the boss when the player or a missile of the boss
 * hits it at rest; a missile turns it at half speed. The type of the attacker is
 * tested a second time to choose the speed.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct RadarState {
    char pad_00[0x8];
    float rotation;                 /* 0x08 */
    float speed;                    /* 0x0C */
} RadarState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RadarState *state;              /* 0x58 */
    char pad_5C[0x14];
    float turned;                   /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float ZillaBotRadar_GetRotationToBoss__FP4Moby(Moby *self);

int ZillaBotRadar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *attacker)
{
    RadarState *state = self->state;

    if (self->mode != 0 || (attacker != g_pActivePlayer->moby && attacker->type->id != 0xDE9FDF43)) {
        return 0;
    }
    self->mode = 1;
    state->speed = attacker->type->id == 0xDE9FDF43 ? 0.5f : 1.0f;
    state->rotation = ZillaBotRadar_GetRotationToBoss__FP4Moby(self) + 25.1327419f;
    self->turned = 0.0f;
    return 0;
}
