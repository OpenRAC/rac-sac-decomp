/* JackHat_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a jack hat: destroys its particle group, stops its sound,
 * emits a firecracker at the moby and plays the closing sound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct JackHatState {
    char pad_00[0x38];
    char group[0x74 - 0x38];        /* +0x38 particle group */
    unsigned int sound_74;          /* +0x74 sound handle */
} JackHatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* +0x30 */
    char pad_3C[0x58 - 0x3C];
    JackHatState *state;            /* +0x58 */
} Moby;

extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int, void *);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(void *h, void *pos, float volume, float pitch, int a, float b, float c, float d);
extern char D_L11_003C92D8[];

void JackHat_Term__FP4Moby(Moby *moby)
{
    JackHatState *st = moby->state;

    PAR_DestroyGroup__FP9PAR_Group(st->group);
    MOBY_StopSound__FUi(st->sound_74);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &moby->pos);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(D_L11_003C92D8, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
