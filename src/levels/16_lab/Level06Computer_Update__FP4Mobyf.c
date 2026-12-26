/* Level06Computer_Update__FP4Mobyf -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for cuff link bombs on the three weak points of the computer: links every bomb
 * that enters a point's trigger to it, shows the hint while the player is near, and once
 * all three are in place starts the countdown to the explosion.
 * The test of a bomb reads the list of the bombs through a second pointer to it, which the
 * compiler merges with the first one. The retail code only shows it by the place of the
 * bomb: it runs through the list in one register, and computes the address of the bomb it
 * has found from the start of the list and the index again.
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
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

typedef struct ComputerParams {
    const Trigger *triggers[3];     /* 0x00 */
    Moby *anchors[3];               /* 0x0C */
    char pad_18[0xC];
    const Trigger *helpTrigger;     /* 0x24 */
} ComputerParams;

typedef struct ComputerState {
    char pad_00[8];
    Moby *bombs[3];                 /* 0x08 */
} ComputerState;

/* "ht_suspension_field" */
extern const char D_L16_002B4B68[];

extern Moby *g_pActivePlayer;
extern unsigned char aCuffLinkBombsAttached[];
extern int Alert_IsPlayerEngaged__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int a, int b);
extern void CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4(Moby *bomb, const MATRIX4 *orientation);
extern void Level06Computer_Explode__FP4Moby(Moby *self);

static __inline__ void AddFlags(Moby *moby, unsigned int flags)
{
    moby->u.flags |= flags;
}

void Level06Computer_Update__FP4Mobyf(Moby *self, float dt)
{
    ComputerParams *params = self->data;
    ComputerState *state = self->vars;

    if (self->state == 0) {
        int i;

        if (!Alert_IsPlayerEngaged__Fv() && !HUDHELP_WasShown__Fi(-359)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->helpTrigger, &g_pActivePlayer->mat.pos))
            do {
                HUDHELP_showHelp__FPCciUibT3(D_L16_002B4B68, -359, 0xFFFFFFFF, 0, 0);
            } while (0);
        if ((state->bombs[0] != 0 && state->bombs[0]->state == 1
             && state->bombs[1] != 0 && state->bombs[1]->state == 1
             && state->bombs[2] != 0 && state->bombs[2]->state == 1)
            || (aCuffLinkBombsAttached[0] && aCuffLinkBombsAttached[1] && aCuffLinkBombsAttached[2])) {
            self->state = 1;
            self->timer = 0.5f;
            return;
        }
        for (i = 0; i < 3; i++) {
            if (state->bombs[i] != 0) {
                if (state->bombs[i]->state == 1)
                    state->bombs[i]->timer = 1e30f;
                if (!(state->bombs[i]->u.flags & 1))
                    state->bombs[i] = 0;
            } else {
                MobyType *type = MOBY_GetType__FUi(0x29E37190);
                Moby *mobys = type->mobys;
                const Moby *list = mobys;
                unsigned int count = type->mobyCount;
                unsigned int j;

                for (j = 0; j < count; j++) {
                    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggers[i], &list[j].mat.pos)) {
                        state->bombs[i] = &mobys[j];
                        CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4(&mobys[j], &params->anchors[i]->mat);
                        AddFlags(params->anchors[i], 0x10);
                        aCuffLinkBombsAttached[i] = 1;
                        return;
                    }
                }
            }
        }
    } else if (self->state == 1) {
        self->timer -= dt;
        if (self->timer <= 0.0f)
            Level06Computer_Explode__FP4Moby(self);
    }
}
