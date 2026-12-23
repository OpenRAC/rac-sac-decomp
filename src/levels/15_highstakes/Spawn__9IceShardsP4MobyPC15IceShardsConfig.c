/* Spawn__9IceShardsP4MobyPC15IceShardsConfig -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a group of ice shards on a moby: stores the settings, lets the
 * concrete class set itself up, creates the visible moby and plays the sound.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct {
    int duration; /* 0x00 */
} IceShardsConfig;

typedef struct {
    short delta;
    short index;
    void (*func)(void *self);
} VTableEntry;

typedef struct {
    VTableEntry entry[4];
} VTable;

typedef struct IceShards {
    char pad_00[8];
    const VTable *vtable;          /* 0x08 */
    const IceShardsConfig *config; /* 0x0C */
    int unk_10;                    /* 0x10 */
    int unk_14;                    /* 0x14 */
    char pad_18[4];
    int timer;                     /* 0x1C */
    Moby *owner;                   /* 0x20 */
    Moby *shards;                  /* 0x24 */
} IceShards;

extern SoundHandle D_L15_0039B470;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int n);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void Spawn__9IceShardsP4MobyPC15IceShardsConfig(IceShards *self, Moby *owner, const IceShardsConfig *config)
{
    const VTableEntry *start;

    self->owner = owner;
    self->config = config;
    self->timer = config->duration;
    self->unk_10 = 0;
    self->unk_14 = 0;
    start = &self->vtable->entry[3];
    start->func((char *)self + start->delta);
    self->shards = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCBEB501B, 0xCBEB501B, owner, 0);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_0039B470, &owner->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
