/* AttachEffect__24KlunkShodowAttackRocketsP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the rocket sound at the moby and attaches the effect to it.
 * The result of attaching the effect is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct KlunkShodowAttackRockets {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} KlunkShodowAttackRockets;

extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const VEC3 *pos, float unk_3, float unk_4, int unk_5,
    float unk_6, float unk_7, float unk_8);
extern int AttachEffect__14EffectCallbackP4Moby(KlunkShodowAttackRockets *self, Moby *moby);

void AttachEffect__24KlunkShodowAttackRocketsP4Moby(KlunkShodowAttackRockets *self, Moby *moby)
{
    self->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xF61F2F65, 0xA05BE780, &moby->pos,
                                                                1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    AttachEffect__14EffectCallbackP4Moby(self, moby);
}
