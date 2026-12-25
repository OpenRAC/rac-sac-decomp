/* Arena3DodgeballCourt_Update__FP4Mobyf -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lights the court while one of its two cannons is active and dims it afterwards.
 */

typedef struct Moby Moby;

typedef struct CourtParams {
    Moby *cannons[2];               /* 0x00 */
} CourtParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CourtParams *params;            /* 0x54 */
    char pad_58[0x14];
    unsigned int color;             /* 0x6C */
};

extern int Arena3DodgeballCannon_IsActive__FP4Moby(Moby *cannon);

void Arena3DodgeballCourt_Update__FP4Mobyf(Moby *self, float dt)
{
    CourtParams *params = self->params;
    int active = 0;

    if (Arena3DodgeballCannon_IsActive__FP4Moby(params->cannons[0])
        || Arena3DodgeballCannon_IsActive__FP4Moby(params->cannons[1])) {
        active = 1;
    }
    if (self->mode == 0) {
        if (active) {
            self->mode = 1;
            self->color = 0xFFFFEE00;
        }
    } else if (!active) {
        self->mode = 0;
        self->color = 0xFF3F3700;
    }
}
