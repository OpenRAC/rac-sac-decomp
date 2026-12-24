/* FireProjectile__18SpiderBot_FireShotPC4VEC3P4VEC3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the shot sound and fires a shot from a position in a direction.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_FireShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} SpiderBot_FireShot;

extern SOUND_ASSET_HANDLE D_L29_003C4E08;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int flag, float range, unsigned char channel, int loop);
extern Moby *ArenaSpiderbotShot_Fire__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *position, const VEC3 *direction);

void FireProjectile__18SpiderBot_FireShotPC4VEC3P4VEC3(SpiderBot_FireShot *self, const VEC3 *position, VEC3 *direction)
{
    Moby *moby = self->machine->moby;

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L29_003C4E08, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    ArenaSpiderbotShot_Fire__FP4MobyPC4VEC3T1(moby, position, direction);
}
