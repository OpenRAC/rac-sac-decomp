/* SOUND_SetPosition__FUiPC4VEC3 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the 3D channel of a sound slot to a world position.
 */

/* One sound channel slot; handles count from one, slot 0 is the null slot. */
struct SoundSlot {
    char pad_00[0x08];
    struct FMOD_Channel *channel;   /* 0x08 */
    void (*callback)(unsigned int); /* 0x0C */
    void *userPointer;              /* 0x10 */
    unsigned int userData0;         /* 0x14 */
    unsigned int userData1;         /* 0x18 */
};

extern struct SoundSlot D_FE_0014152C[];

typedef struct {
    float x, y, z;
} VEC3;

extern int set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(struct FMOD_Channel *channel, const VEC3 *pos, const VEC3 *vel);

void SOUND_SetPosition__FUiPC4VEC3(unsigned int id, const VEC3 *pos)
{
    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(slot->channel, pos, 0);
    }
}
