/* Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the sound events of arena animations: finds the normal and the
 * champion version of the sound once, then plays the one the moby needs.
 */

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int type;              /* 0x24 */
    int flags;                      /* 0x28 */
    unsigned int bank;              /* 0x2C */
    char pad_30[0x4];
    unsigned int name;              /* 0x34 */
    char pad_38[0x4];
    SoundHandle sound;              /* 0x3C */
    SoundHandle championSound;      /* 0x44 */
} GDE_AnimEvent;

extern const char D_L01_00293B68[];
extern void LOADER_FindSound__FUiUi(SoundHandle *result, unsigned int bank, unsigned int name);
extern unsigned int SIG_ConcatCI__FUiPCc(unsigned int signature, const char *text);
extern int LLSOUND_IsSoundAssetValid__FRC18SOUND_ASSET_HANDLE(const SoundHandle *h);
extern int SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(SoundHandle *h);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

int Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (event->type == 0x0FDA0134) {
        int isChampion = 0;
        unsigned int id = self->type->forms[self->form].id;
        const SoundHandle *normal;
        const SoundHandle *sound;
        SoundHandle handle;

        if (id == 0xEBDE9250 || id == 0x678A6238 || id == 0x51798081
            || id == 0x0E49420F || id == 0xB959F1EE || id == 0x93DC5219) {
            isChampion = 1;
        }
        normal = &event->sound;
        if (!(event->flags & 0x80000000)) {
            unsigned int name = event->name;

            LOADER_FindSound__FUiUi(&handle, event->bank, name);
            event->sound = handle;
            LOADER_FindSound__FUiUi(&handle, event->bank, SIG_ConcatCI__FUiPCc(name, D_L01_00293B68));
            event->championSound = handle;
            event->flags |= 0x80000000;
        }
        sound = isChampion ? &event->championSound : normal;
        if (LLSOUND_IsSoundAssetValid__FRC18SOUND_ASSET_HANDLE(sound)) {
            handle = *sound;
            if (SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(&handle)) {
                if (!(self->flags & 0x100000)) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, sound, 1.0f, 1.0f, 1, 1.0f, 0, 1);
                    self->flags |= 0x100000;
                }
            } else {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, sound, 1.0f, 1.0f, 1, 1.0f, 0, 1);
            }
        }
        return 1;
    }
    return 0;
}
