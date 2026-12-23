/* GadgetBotPanel_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a panel into smoking pieces when a gadget bot hits it with the right number of bots
 * on the stack; everything else leaves it whole.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

/* How many stacked bots a kind of panel takes. */
typedef struct PanelInfo {
    int unk_00;                     /* 0x00 */
    int minBots;                    /* 0x04 */
    int maxBots;                    /* 0x08 */
} PanelInfo;

typedef struct PanelState {
    int broken;                     /* 0x00 */
    char pad_04[8];
    unsigned char kind;             /* 0x0C */
} PanelState;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

#define GADGET_BOT_ID 0xA75103E8

extern PanelInfo D_L04_002CCF38[];
extern LWSHRAPNEL_Group D_L04_003D26D8[];
extern unsigned int GadgetBot_GetNumBotsOnStack__Fv(void);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
                                                                      const Moby *moby,
                                                                      const VEC3 **pieces);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const void *pos, float f0, float f1,
                                                         int flag, float f2, float f3, float f4);

int GadgetBotPanel_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *source)
{
    PanelState *state = self->state;
    PanelInfo *info;
    int numBots;
    const VEC3 *pieces[16];
    LWSHRAPNEL_Group *group;
    int i;

    if (state->broken)
        return 0;
    if (source != 0 && source->type->id != GADGET_BOT_ID)
        return -1;
    info = &D_L04_002CCF38[state->kind];
    numBots = GadgetBot_GetNumBotsOnStack__Fv();
    if (numBots < info->minBots || numBots > info->maxBots)
        return 0;
    group = &D_L04_003D26D8[self->form];
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, pieces);
    for (i = 0; i < group->count; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0)
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                           &group->models[i], 0)->w);
    }
    state->broken = 1;
    self->drawFlags = 4;
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xD3D05CE6, 0x567A728B, &self->pos, 1.0f, 1.0f, 1,
                                                  1.0f, 1.0f, 1.0f);
    return 3;
}
