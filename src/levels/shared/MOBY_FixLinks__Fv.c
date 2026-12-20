/* MOBY_FixLinks__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks every moby in the scene and calls its class's link-fixing callback
 * when the class provides one.
 */

typedef struct Moby Moby;

typedef struct MobyCallbacks {
    char pad_00[0x24];
    void (*fixLinks)(Moby *moby); /* 0x24 */
} MobyCallbacks;

typedef struct MobyClass {
    char pad_00[0x10];
    MobyCallbacks *callbacks;     /* 0x10 */
} MobyClass;

struct Moby {
    char pad_00[0x40];
    MobyClass *mobyClass;         /* 0x40 */
    char pad_44[0x3C];
};

typedef struct Scene {
    char pad_00[0x44];
    Moby *mobys;                  /* 0x44 */
    int mobyCount;                /* 0x48 */
} Scene;

extern Scene *G_UberBOG;

void MOBY_FixLinks__Fv(void)
{
    Moby *moby = G_UberBOG->mobys;
    Moby *end = moby + G_UberBOG->mobyCount;

    for (; moby != end; moby++) {
        void (*fixLinks)(Moby *) = moby->mobyClass->callbacks->fixLinks;

        if (fixLinks != 0)
            fixLinks(moby);
    }
}
