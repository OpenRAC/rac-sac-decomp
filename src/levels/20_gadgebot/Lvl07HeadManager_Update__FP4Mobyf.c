/* Lvl07HeadManager_Update__FP4Mobyf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps one gadgebot helmet available: once the helmet it made is gone and no
 * other one lies in the area, creates a new helmet from the original one. The
 * manager removes itself when its gadgebot widget is active.
 */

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
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

typedef struct HeadManagerParams {
    Moby *widget;                   /* 0x00 */
    const Trigger *area;            /* 0x04 */
    Moby *original;                 /* 0x08 */
} HeadManagerParams;

typedef struct HeadManagerState {
    Moby *helmet;                   /* 0x00 */
} HeadManagerState;

extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern MobyType *GadgetBotHelm_GetType__Fv(void);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void *LEVEL_GetBackupMobyPvars__FP4Moby(Moby *moby);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int formId, const MATRIX4 *mat, unsigned int flags, void *pvars);

void Lvl07HeadManager_Update__FP4Mobyf(Moby *self, float elapsed)
{
    HeadManagerParams *params = self->data;
    HeadManagerState *state = self->vars;
    Moby *original;
    unsigned int i;

    if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widget)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (state->helmet && (state->helmet->u.flags & 7) != 1) {
        for (i = 0; i < GadgetBotHelm_GetType__Fv()->mobyCount; i++) {
            Moby *helmet = &GadgetBotHelm_GetType__Fv()->mobys[i];

            if ((helmet->u.flags & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &helmet->mat.pos))
                return;
        }
        original = params->original;
        state->helmet = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(original->type, original->type->forms[original->form].id,
            LEVEL_GetBackupMobyMatrix__FPC4Moby(original), 2, LEVEL_GetBackupMobyPvars__FP4Moby(original));
    }
}
