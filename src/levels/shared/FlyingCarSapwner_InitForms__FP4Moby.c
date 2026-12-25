/* FlyingCarSapwner_InitForms__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the forms a flying car spawner may use: for every enabled entry of its
 * settings, looks the signature of the form up in the moby type and adds the
 * index to the list of the spawner.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    int signature;                      /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                    /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;             /* 0x48 */
} MobyType;

typedef struct SpawnerParams {
    char pad_00[0x38];
    unsigned char useForm[16];          /* 0x38 */
} SpawnerParams;

typedef struct SpawnerState {
    char pad_00[8];
    int forms[16];                      /* 0x08 */
    int numForms;                       /* 0x48 */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x10];
    SpawnerParams *params;              /* 0x54 */
    SpawnerState *state;                /* 0x58 */
} Moby;

extern int g_fcs_formSigs[16];
extern void FlyingCarSpawner_Debug_FormData__FP4Moby(Moby *moby);

void FlyingCarSapwner_InitForms__FP4Moby(Moby *self)
{
    SpawnerState *state = self->state;
    SpawnerParams *params = self->params;
    unsigned int i;
    unsigned int form;

    state->numForms = 0;
    for (i = 0; i < 16; i++) {
        if (params->useForm[i]) {
            for (form = 0; form < self->type->numForms; form++) {
                if (self->type->forms[form].signature == g_fcs_formSigs[i]) {
                    state->forms[state->numForms++] = form;
                    break;
                }
            }
        }
    }
    FlyingCarSpawner_Debug_FormData__FP4Moby(self);
}
