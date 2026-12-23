/* StaticMidge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 1100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a midge: alerts it at the point of the hit, turns it towards the damage,
 * passes the damage to its state machine and counts kills for a skill point.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct AlertData {
    char pad_00[0x18];
    const void *config; /* 0x18 */
    char pad_1C[0x1C];
} AlertData;

typedef struct MidgeState {
    float health; /* 0x00 */
    char pad_04[0x1C];
    AlertData alert; /* 0x20 */
    char machine[0x4]; /* 0x58 */
} MidgeState;

typedef struct MidgeParams {
    char pad_00[0x34];
    struct Moby *alertGroup; /* 0x34 */
    char pad_38[0x15];
    unsigned char alertOnDamage; /* 0x4D */
} MidgeParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x10];
    MidgeParams *params; /* 0x54 */
    MidgeState *state; /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0x8];
    unsigned char kills; /* 0x08 */
    char pad_09[0x3];
    unsigned char unk_0C; /* 0x0C */
} SkillPointTempData;

extern const VEC3 G_UpVector;
extern SkillPointTempData g_skillPointTempData;

extern float sqrtf(float x);
extern int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(Moby *group, Moby *self, const void *config, AlertData *alert, const MATRIX4 *matrix, const VEC3 *pos, unsigned int level);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *group, Moby *self, AlertData *alert, int level, const VEC3 *pos);
extern void GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(VEC4 *out, const MATRIX4 *matrix, const VEC4 *impact, const VEC4 *direction, Moby *source);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(void *machine, float damage, int type, int strength, const VEC4 *impact, const VEC4 *direction, Moby *source);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Gives a vector unit length in the ground plane; false if it has none. */
static __inline__ unsigned char NormalizeXZ(VEC4 *v)
{
    float len2 = v->x * v->x + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->z = inv * v->z;
    return 1;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Every damage type but one alerts the midge. */
static __inline__ int RaisesAlert(int type)
{
    return type != 14;
}

int StaticMidge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *impact, const VEC4 *direction, Moby *source)
{
    MidgeState *state = self->state;
    MidgeParams *params = self->params;
    VEC3 pos;
    VEC4 damageDir;
    int result;

    if (impact != 0) {
        Copy3(&pos, impact);
    } else if (source != 0) {
        Copy3(&pos, &source->matrix.pos);
    } else if (direction != 0) {
        Add(&pos, &self->matrix.pos, direction);
    } else {
        Add(&pos, &self->matrix.pos, &self->matrix.forward);
    }

    if (RaisesAlert(type)) {
        Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(params->alertGroup, self, state->alert.config, &state->alert, &self->matrix, &pos, 2);
        GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(&damageDir, &self->matrix, impact, direction, source);
        damageDir.w = 0.0f;
        if (NormalizeXZ(&damageDir)) {
            BuildBasis(&self->matrix, &damageDir, &G_UpVector);
        }
        if (params->alertOnDamage) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertGroup, self, &state->alert, 3, 0);
        }
    }

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(state->machine, damage, type, strength, impact, direction, source);
    if (result == -1) {
        state->health -= damage;
    }
    if (g_skillPointTempData.unk_0C >= 1 && g_skillPointTempData.unk_0C < 0x40 && result == 3 && source != 0) {
        unsigned int id = source->type->id;

        if (id == 0x307D451B || id == 0xE75263F8 || id == 0x0CAD4AF1) {
            g_skillPointTempData.kills++;
        }
    }
    return result;
}
