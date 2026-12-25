/* GBNavArea_Update__FP4Mobyf -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the gadgebots between the two navigation meshes of an area: one that
 * uses the inner mesh leaves it when neither it nor its target is inside, one
 * that walks up to the entrance with a target inside takes it.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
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

typedef struct Trigger Trigger;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

typedef struct GBNavAreaParams {
    int field_00;
    const Trigger *inside;          /* 0x04 */
    const Trigger *entrance;        /* 0x08 */
} GBNavAreaParams;

typedef struct GBNavAreaState {
    unsigned int innerMesh;         /* 0x00 */
    unsigned int outerMesh;         /* 0x04 */
    unsigned int botsInside;        /* 0x08, one bit for each gadgebot */
} GBNavAreaState;

extern MobyType *GadgetBot_GetType__Fv(void);
extern void GadgetBot_GetTargetPos__FP4MobyP4VEC2(Moby *bot, VEC2 *pos);
extern int GadgetBot_SwitchNavMesh__FP4MobyUi(Moby *bot, unsigned int mesh);

static __inline__ void SetFlat(VEC3 *out, const VEC2 *flat)
{
    out->x = flat->x;
    out->z = flat->y;
}

static __inline__ int ShiftedMask(int mask, int shift)
{
    return mask << shift;
}

void GBNavArea_Update__FP4Mobyf(Moby *self, float elapsed)
{
    GBNavAreaParams *params = self->data;
    GBNavAreaState *state = self->vars;
    MobyType *type = GadgetBot_GetType__Fv();
    unsigned int i;

    for (i = 0; i < type->mobyCount; i++) {
        Moby *bot = &type->mobys[i];
        VEC2 target;

        if (state->botsInside & ShiftedMask(1, i)) {
            VEC3 pos;

            GadgetBot_GetTargetPos__FP4MobyP4VEC2(bot, &target);
            SetFlat(&pos, &target);
            pos.y = bot->mat.pos.y;
            if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->inside, &bot->mat.pos)
                || !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->inside, &pos)) {
                if (GadgetBot_SwitchNavMesh__FP4MobyUi(bot, state->outerMesh))
                    state->botsInside &= ~ShiftedMask(1, i);
            }
        } else if ((bot->u.flagBytes.low & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->entrance, &bot->mat.pos)) {
            VEC3 pos;

            GadgetBot_GetTargetPos__FP4MobyP4VEC2(bot, &target);
            SetFlat(&pos, &target);
            pos.y = bot->mat.pos.y;
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->inside, &pos)) {
                if (GadgetBot_SwitchNavMesh__FP4MobyUi(bot, state->innerMesh))
                    state->botsInside |= ShiftedMask(1, i);
                break;
            }
        }
    }
}
