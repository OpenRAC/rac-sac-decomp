/* Lvl03Salad_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby link in the object's parameters. On success the draw
 * distance is set and 1 is returned; otherwise the setup fails with 0.
 */
typedef struct Moby {
    char pad_00[0x54];
    void *params;           /* 0x54 */
    char pad_58[0x1E];
    unsigned char drawDistance; /* 0x76 */
} Moby;

extern unsigned char MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);

int Lvl03Salad_Init__FP4Moby(Moby *self)
{
    if (!MOBY_InitMobyLink__FP8MobyLinkb(self->params, 0)) {
        return 0;
    } else {
        self->drawDistance = 40;
        return 1;
    }
}
