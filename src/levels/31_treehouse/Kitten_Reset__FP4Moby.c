/* Kitten_Reset__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the kitten hunt: resets the other kittens, plays the sound and removes this one.
 * The handle of the sound is dropped.
 */

struct Moby;
struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L31_00387F30;

extern void NotKitten_Reset__Fv(void);
extern void MayBeKitten_Reset__Fv(void);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    struct Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a,
    float distance, unsigned char b, int c);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void Kitten_Reset__FP4Moby(struct Moby *self)
{
    NotKitten_Reset__Fv();
    MayBeKitten_Reset__Fv();
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L31_00387F30, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
