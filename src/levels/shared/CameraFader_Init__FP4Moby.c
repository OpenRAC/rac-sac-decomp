/* CameraFader_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the object fully opaque and marks it as not fading.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
    unsigned int tint;              /* 0x68 */
} Moby;

void CameraFader_Init__FP4Moby(Moby *self)
{
    self->tint = 0xFFFFFFFF;
    self->flags &= ~0x40;
}
