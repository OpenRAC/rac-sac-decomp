/* BoltThief_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage handler of the bolt thief: a hit makes noise and alerts it, either
 * fully or to a point near the player, then the active state takes the damage
 * and the health goes down if it was accepted.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                  /* 0x10 */
} AlertData;

typedef struct BoltThiefParams {
    char pad_00[0x38];
    Moby *field_38;             /* 0x38 */
    char pad_3C[0x7E - 0x3C];
    unsigned char field_7E;     /* 0x7E */
} BoltThiefParams;

typedef struct BoltThiefState {
    float health;               /* 0x00 */
    char pad_04[0x44 - 0x04];
    AlertData alert;            /* 0x44 */
    char pad_58[0xD0 - 0x58];
    int machine;                /* 0xD0 */
} BoltThiefState;

typedef struct ActivePlayerRef {
    Moby *player;
} ActivePlayerRef;

extern ActivePlayerRef g_pActivePlayer;

typedef struct EnemyCryForHelp {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} EnemyCryForHelp;

extern EnemyCryForHelp G_defaultEnemyCryForHelp;
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const void *pos, unsigned int e, int f);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *target, Moby *moby, AlertData *data, int level, const void *pos);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(void *machine, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source);

static __inline__ void CryForHelp(const EnemyCryForHelp *cry, const void *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(cry->field_00, cry->field_04, cry->field_08, cry->field_0C, pos, cry->field_10, cry->field_14);
}

static __inline__ int IsDamageType(int type, int other)
{
    return type == other;
}

static __inline__ void CopyPos(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int BoltThief_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source)
{
    BoltThiefParams *params = self->params;
    BoltThiefState *state = self->state;
    int result;

    if (!IsDamageType(type, 14)) {
        CryForHelp(&G_defaultEnemyCryForHelp, point);
        if (params->field_7E) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->field_38, self, &state->alert, 3, 0);
        } else if (state->alert.level < 3) {
            VEC4 pos;

            CopyPos(&pos, &g_pActivePlayer.player->pos);
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &pos, 0, 0);
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->field_38, self, &state->alert, 2, &pos);
        }
    }
    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&state->machine, damage, type, strength, point, direction, source);
    if (result == -1) {
        state->health -= damage;
    }
    return result;
}
