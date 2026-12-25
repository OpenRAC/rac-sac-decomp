/* OperaButterflyVerse_Update__FP4Mobyf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the verse is active, tilts the camera and goes to the next mode as soon
 * as the lowest flag of the linked moby is clear.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    MobyLink *link;                 /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
};

extern void OperaButterflyVerse_TiltCamera__Fv(void);

void OperaButterflyVerse_Update__FP4Mobyf(Moby *self, float dt)
{
    MobyLink *link = self->link;

    if (self->mode == 1) {
        OperaButterflyVerse_TiltCamera__Fv();
        if (!(link->moby->flags & 1)) {
            self->mode = 2;
        }
    }
}
