/* DanceGuest_Init__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle animation of a dance guest according to its variant and
 * remembers the guest type; fails for an unknown variant.
 * The last variant test is always true at that point; the retail code makes it too.
 */

typedef struct GuestParams {
    unsigned int variant;   /* 0x00 */
} GuestParams;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelId;   /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;        /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;            /* 0x40 */
    unsigned char form;        /* 0x44 */
    char pad_45[0xF];
    GuestParams *params;       /* 0x54 */
    char pad_58[0x1C];
    unsigned short drawFlags;  /* 0x74 */
    char pad_76[2];
    unsigned int unk_78 : 16;  /* 0x78 */
    unsigned int unk_7A : 4;
    unsigned int unk_7A_4 : 12;
} Moby;

extern const unsigned int D_L07_00298EB8[];
typedef struct GuestTypeSlot {
    MobyType *type;
} GuestTypeSlot;

extern GuestTypeSlot D_L07_0025B0DC;
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

int DanceGuest_Init__FP4Moby(Moby *self)
{
    GuestParams *params = self->params;

    if (params->variant >= 3) {
        return 0;
    }
    if (self->type->forms[self->form].modelId == 0xFF05D552) {
        self->drawFlags = D_L07_00298EB8[params->variant];
        if (params->variant == 0) {
            MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 2);
        } else if (params->variant == 1) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        } else if (params->variant == 2) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
        }
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    }
    D_L07_0025B0DC.type = self->type;
    self->unk_7A = 2;
    return 1;
}
