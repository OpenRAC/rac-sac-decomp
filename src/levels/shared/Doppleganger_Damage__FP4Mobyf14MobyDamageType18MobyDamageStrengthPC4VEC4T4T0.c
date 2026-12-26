/* Doppleganger_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage handler of the doppleganger: unless it cannot be hurt, a hit alerts it
 * and makes noise, then the active state takes the damage and the health goes
 * down when the state leaves that to the object.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct AlertData { char data[0x18]; } AlertData;

typedef struct DopplegangerParams {
    char pad_00[0x38];
    Moby *alertGroup;               /* 0x38 */
    char pad_3C[0x24];
    unsigned char invulnerable;     /* 0x60 */
    char pad_61[0x23];
    unsigned char fullAlert;        /* 0x84 */
} DopplegangerParams;

typedef struct DopplegangerState {
    float health;                   /* 0x00 */
    char pad_04[0x40];
    AlertData alert;                /* 0x44 */
    char pad_5C[0x80];
    int machine;                    /* 0xDC */
} DopplegangerState;

typedef struct EnemyCryForHelp {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} EnemyCryForHelp;

extern EnemyCryForHelp G_defaultEnemyCryForHelp;
extern const char D_L19_002BA7D8[];
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int e, int f);
extern void Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(Moby *group, Moby *moby, const void *config, AlertData *data, const MATRIX4 *mat, const VEC4 *pos, unsigned int level);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *group, Moby *moby, AlertData *data, int level, const VEC3 *pos);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(void *machine, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source);

static __inline__ void CryForHelp(const EnemyCryForHelp *cry, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(cry->field_00, cry->field_04, cry->field_08, cry->field_0C, pos, cry->field_10, cry->field_14);
}

static __inline__ int IsDamageType(const int *type, int other)
{
    return *type == other;
}

int Doppleganger_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source)
{
    DopplegangerParams *params = self->data;
    DopplegangerState *state;
    int result;

    if (params->invulnerable)
        return 0;
    state = self->vars;
    if (!IsDamageType(&type, 14)) {
        Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(params->alertGroup, self, D_L19_002BA7D8, &state->alert, &self->mat, point, 2);
        CryForHelp(&G_defaultEnemyCryForHelp, &self->mat.pos);
        if (params->fullAlert)
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertGroup, self, &state->alert, 3, 0);
    }
    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&state->machine, damage, type, strength, point, direction, source);
    if (result == -1)
        state->health -= damage;
    return result;
}
