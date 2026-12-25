/* Ratchet_TypeInit__FP8MobyType -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the hero before his moby exists and loads his footstep sounds.
 */

typedef struct MobyType MobyType;
typedef struct FootstepSounds FootstepSounds;

extern FootstepSounds D_L03_003DA838;

extern void RATCHET_PreMobyInit__Fv(void);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int id);

void Ratchet_TypeInit__FP8MobyType(MobyType *type)
{
    RATCHET_PreMobyInit__Fv();
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003DA838, 0x6DBE0EA3, 0x36919224);
}
