/* SpiderBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Alerts the spider bot to the place the damage came from, hands the damage to
 * its state machine and plays the hit sound when it was hurt.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
    float w;                    /* 0xC */
} VEC4;

typedef struct Moby Moby;

typedef struct SpiderBotParams {
    Moby *alertController;      /* 0x0 */
} SpiderBotParams;

typedef struct Alert_Data {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    float x;                    /* 0x08 */
    float z;                    /* 0x0C */
    int unk_10;                 /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;           /* 0x0 */
    const void *config;         /* 0x4 */
    Moby *controller;           /* 0x8 */
} AlertBehaviorData;

typedef struct EnemyStateMachine {
    char pad_00[0x14];
} EnemyStateMachine;

typedef struct SpiderBotContent {
    char pad_00[0x58];
    Alert_Data alert;            /* 0x58 */
    AlertBehaviorData behavior; /* 0x6C */
    char pad_78[0x1C];
    EnemyStateMachine machine;  /* 0x94 */
} SpiderBotContent;

struct Moby {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    SpiderBotParams *params;    /* 0x54 */
    SpiderBotContent *content;  /* 0x58 */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;          /* 0x0 */
    unsigned int id;            /* 0x4 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L29_003C4E10;
extern int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *controller, Moby *self, const void *config, Alert_Data *data, const void *matrix, const VEC3 *pos,
    unsigned int level);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    EnemyStateMachine *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *source);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *sound,
                                                                float volume, float pitch, int flag, float range,
                                                                unsigned char channel, int loop);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Offset(VEC3 *out, const VEC4 *a, float x, float y, float z)
{
    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

int SpiderBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
                                                                              int strength, const VEC4 *position,
                                                                              const VEC4 *direction, Moby *source)
{
    SpiderBotContent *content = self->content;
    SpiderBotParams *params = self->params;
    VEC3 origin;
    int result;

    if (position != 0) {
        Set(&origin, position->x, position->y, position->z);
    } else if (source != 0) {
        Copy(&origin, &source->pos);
    } else if (direction != 0) {
        Offset(&origin, &self->pos, direction->x, direction->y, direction->z);
    } else {
        Add(&origin, &self->pos, &self->up);
    }
    Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
        params->alertController, self, content->behavior.config, &content->alert, self, &origin, 2);
    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &content->machine, damage, type, strength, position, direction, source);
    if (result == 2 || result == 3) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4E10, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return result;
}
