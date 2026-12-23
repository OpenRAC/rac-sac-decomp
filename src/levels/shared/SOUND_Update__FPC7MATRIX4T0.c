/* SOUND_Update__FPC7MATRIX4T0 -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the 3D listener to the given camera, updates the stream loaders and the
 * sound system, then walks the 64 sound slots: slots waiting to be stopped and
 * slots whose channel has finished are released, the others run their callback.
 */

typedef struct System System;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct FMOD_VECTOR {
    float x, y, z;
} FMOD_VECTOR;

typedef struct SndStreamLoader {
    char pad_00[0x24];
} SndStreamLoader;

typedef struct SoundSlot {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void *channel;                          /* 0x08 */
    void (*callback)(unsigned int handle);  /* 0x0C */
    void *user;                             /* 0x10 */
    int flags;                              /* 0x14 */
    int unk_18;                             /* 0x18 */
} SoundSlot;

extern System *SOUND_GetSystem__Fv(void);
extern int set3DListenerAttributes__Q24FMOD6SystemiPC11FMOD_VECTORN32(System *self, int listener,
    const FMOD_VECTOR *pos, const FMOD_VECTOR *vel, const FMOD_VECTOR *forward, const FMOD_VECTOR *up);
extern int update__Q24FMOD6System(System *self);
extern int stop__Q24FMOD7Channel(void *channel);
extern int isPlaying__Q24FMOD7ChannelPb(void *channel, unsigned char *playing);
extern void func_FE_011548(SndStreamLoader *loader);
extern SndStreamLoader D_FE_00141478[5];
extern unsigned int D_FE_00141530[2];       /* slots in use */
extern unsigned int D_FE_00141538[2];       /* slots waiting to be stopped */
extern SoundSlot D_FE_00141548[64];

static __inline__ void RunCallback(SoundSlot *slot, unsigned int handle)
{
    if (slot->callback != 0) {
        slot->callback(handle);
    }
}

static __inline__ unsigned int TestBit(const unsigned int *bits, int index)
{
    return bits[index >> 5] & (1 << (index & 31));
}

static __inline__ void ClearBit(unsigned int *bits, int index)
{
    bits[index >> 5] &= ~(1 << (index & 31));
}

static __inline__ int HasFinished(void *channel, unsigned char *playing)
{
    return isPlaying__Q24FMOD7ChannelPb(channel, playing) != 0 || !*playing;
}

void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *position, const MATRIX4 *orientation)
{
    System *system = SOUND_GetSystem__Fv();
    unsigned int n;
    int i;

    if (system == 0) {
        return;
    }
    if (position != 0) {
        FMOD_VECTOR pos;
        FMOD_VECTOR vel;
        FMOD_VECTOR forward;
        FMOD_VECTOR up;

        pos.x = position->pos.x;
        pos.y = position->pos.y;
        pos.z = position->pos.z;
        forward.x = -orientation->fwd.x;
        forward.y = -orientation->fwd.y;
        forward.z = -orientation->fwd.z;
        up.x = orientation->up.x;
        up.y = orientation->up.y;
        up.z = orientation->up.z;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        set3DListenerAttributes__Q24FMOD6SystemiPC11FMOD_VECTORN32(system, 0, &pos, &vel, &forward, &up);
    }
    for (n = 0; n < 5; n++) {
        func_FE_011548(&D_FE_00141478[n]);
    }
    update__Q24FMOD6System(system);
    for (i = 0; i < 64; i++) {
        SoundSlot *slot = &D_FE_00141548[i];
        unsigned char playing = 0;

        if (TestBit(D_FE_00141538, i)) {
            if (stop__Q24FMOD7Channel(slot->channel) == 0) {
                ClearBit(D_FE_00141538, i);
                ClearBit(D_FE_00141530, i);
                slot->unk_00 = 0;
                slot->unk_04 = 0;
                slot->callback = 0;
                slot->user = 0;
                slot->flags = 0;
                slot->unk_18 = 0;
            }
        } else {
            unsigned char finished = HasFinished(slot->channel, &playing);

            if (finished) {
                ClearBit(D_FE_00141530, i);
                slot->unk_00 = 0;
                slot->unk_04 = 0;
            } else {
                RunCallback(slot, i + 1);
            }
        }
    }
}
