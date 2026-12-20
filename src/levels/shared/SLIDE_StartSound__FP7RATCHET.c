/* SLIDE_StartSound__FP7RATCHET -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the slide sounds: a surface sound from the ground under the ratchet,
 * then one of two slide sounds chosen by the current mode byte.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_053178.c.
 */
struct RatchetSlide {
    char pad_00[0x260];
    void *moby;                 /* 0x260 */
};

struct CollInfo {
    char pad_00[0x0E];
    unsigned short surf;        /* 0x0E */
    char pad_10[0x10];
};

struct SurfDef {
    char pad_00[0x08];
    void *snd;                  /* 0x08 */
    char pad_0C[0x04];
};

struct SlideMode {
    char pad_00[0x46];
    unsigned char b46;          /* 0x46 */
};

struct SlideCur {
    char pad_00[0x2C];
    struct SlideMode *p2C;      /* 0x2C */
    float vec30[3];             /* 0x30 */
};

extern struct SurfDef *G_collisionSurfaceTypeDefs;
extern char D_L03_003DDE68[];
extern struct SlideCur D_L03_003DDE38;
extern void *G_slidePSandSound;

extern int MOBY_DefaultGetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby(float *p0, float *p1, void *p2, void *o);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(void *moby, void *snd, void *p, int a, int b, void *c, int d, void *e);

void SLIDE_StartSound__FP7RATCHET(struct RatchetSlide *self)
{
    struct CollInfo info;
    struct SurfDef *def;

    if (MOBY_DefaultGetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby(0, 0, &info, self->moby)) {
        def = G_collisionSurfaceTypeDefs + info.surf;
        if (def->snd != 0) {
            MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, def->snd, D_L03_003DDE68, 0, 0, 0, 0, 0);
        }
    }
    if (D_L03_003DDE38.p2C->b46 == 1) {
        MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, G_slidePSandSound, 0, 0, 0, 0, 0, 0);
    }
    if (D_L03_003DDE38.p2C->b46 == 2) {
        MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, G_slidePSandSound, D_L03_003DDE38.vec30, 0, 0, 0, 0, 0);
    }
}
