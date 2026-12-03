/* Return the current sound system pointer. */

struct SoundSystem;
struct SoundContext {
    unsigned char prefix[0x1C0A4];
    struct SoundSystem *system;
};

extern struct SoundContext *D_FE_0F06F4;

struct SoundSystem *SOUND_GetSystem__Fv(void)
{
    return D_FE_0F06F4->system;
}
