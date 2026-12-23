/* Lvl03Armor_Attack__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack of an armor that waits for it: clears the waiting flag,
 * sets the start angle, creates the ribbon trail and plays the attack sound.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 begins with the ribbon group */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float angle;                    /* 0x70 */
} Moby;

typedef struct RibbonLimit {
    int capacity;                   /* 0x00 */
} RibbonLimit;

extern RibbonLimit D_L07_0025BFBC;
extern const char D_L07_00299CA8[];

extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    void *group, int capacity, const void *settings);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const void *pos, float volume, float pitch, int a, float b, float c, float d);

void Lvl03Armor_Attack__FP4Moby(Moby *self)
{
    if (self->flags & 0x10) {
        self->phase = 0;
        self->flags &= ~0x10;
        self->angle = 1.83259583f;
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            self->state, D_L07_0025BFBC.capacity, D_L07_00299CA8);
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x7DB62EBA, 0, 1.0f, 1.0f, 1,
                                                      1.0f, 1.0f, 1.0f);
        self->mode = 1;
    }
}
