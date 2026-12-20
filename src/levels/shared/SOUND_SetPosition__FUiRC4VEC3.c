/* SOUND_SetPosition__FUiRC4VEC3 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the 3D sound channel in the given slot to a world position. Slot 0
 * is the null slot and is ignored.
 */

struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
};

struct FMODVector {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
};

/* One sound channel slot; the FMOD channel handle sits at 0x08. */
struct SoundChannelSlot {
    unsigned char pad_00[0x08];
    void *channel;              /* 0x08 */
    unsigned char pad_0C[0x10];
};

extern struct SoundChannelSlot D_FE_0014152C[];
extern void set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(void *channel,
                                                              const struct FMODVector *pos,
                                                              const struct FMODVector *vel);

void SOUND_SetPosition__FUiRC4VEC3(unsigned int slot, const struct VEC3 *pos)
{
    struct FMODVector p;
    struct SoundChannelSlot *s;

    if (slot != 0) {
        s = &D_FE_0014152C[slot];
        p.x = pos->x;
        p.y = pos->y;
        p.z = pos->z;
        set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(s->channel, &p, 0);
    }
}
