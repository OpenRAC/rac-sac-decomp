/* FountainPen_InitType__FP8MobyType -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the moby types and the sounds that the fountain pen uses.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;


struct MobyType;

extern const unsigned int D_L01_002ABFA8[6];
extern struct MobyType *D_L01_003B1D48[6];
extern SOUND_ASSET_HANDLE D_L01_003ACE48;
extern SOUND_ASSET_HANDLE G_fountainPenSoundHandle[3];
extern const unsigned int D_L01_002AC008[3];

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void FountainPen_InitType__FP8MobyType(struct MobyType *type)
{
    int i;

    for (i = 0; i < 6; i++)
        D_L01_003B1D48[i] = MOBY_GetType__FUi(D_L01_002ABFA8[i]);
    LoadSound(&D_L01_003ACE48, 0xAA2CD93E, 0x8FCE367C);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(G_fountainPenSoundHandle, 0xB1001F57, D_L01_002AC008, 3);
}
