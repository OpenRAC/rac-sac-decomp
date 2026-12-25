/* GCP_AnimSetSpeed__FP16GiantClankPlayerf -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the speed of the active animation, as a multiple of the speed that its
 * table entry gives. Does nothing when no animation is active.
 */

typedef struct AnimEntry {
    float speed;                    /* 0x00 */
    char pad_04[0xC];
} AnimEntry;

typedef struct AnimInstance {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimInstance;

typedef struct Moby {
    char pad_00[0x48];
    AnimInstance *anim;             /* 0x48 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0xBBC - 0x264];
    int animState;                  /* 0xBBC */
} GiantClankPlayer;

extern AnimEntry D_L05_00238370[];

void GCP_AnimSetSpeed__FP16GiantClankPlayerf(GiantClankPlayer *self, float speed)
{
    int anim = self->animState;

    if (~anim) {
        self->moby->anim->speed = speed * D_L05_00238370[anim].speed;
    }
}
