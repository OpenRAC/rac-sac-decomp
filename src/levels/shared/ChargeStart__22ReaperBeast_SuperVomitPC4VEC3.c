/* ChargeStart__22ReaperBeast_SuperVomitPC4VEC3 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the charge sound on the beast and keeps its handle so that it can be
 * stopped later.
 */

typedef struct Moby Moby;
typedef struct VEC3 VEC3;
typedef struct { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[0x3C];
    int chargeSound;            /* 0x3C */
} VomitData;

typedef struct {
    char pad_00[0xC];
    VomitData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} ReaperBeast_SuperVomit;

extern const SOUND_ASSET_HANDLE D_L03_003D75B0[];

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float distance, unsigned char priority, int loop);

void ChargeStart__22ReaperBeast_SuperVomitPC4VEC3(ReaperBeast_SuperVomit *self, const VEC3 *target)
{
    VomitData *data = self->machine->data;

    data->chargeSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->machine->moby, D_L03_003D75B0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
