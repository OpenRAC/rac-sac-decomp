/* Update__13GooSplashType -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the life of every goo splash, emits those that go on and detaches
 * from their moby those whose time is up.
 */

struct Moby;

typedef struct GooSplashVtable {
    char pad_00[0x8];
    short postAnimDelta;        /* 0x08 */
    short postAnimIndex;
    void (*postAnim)(void *self, struct Moby *moby);
    short killDelta;            /* 0x10 */
    short killIndex;
    void (*kill)(void *self, struct Moby *moby);
    char pad_18[0x8];
    short detachDelta;          /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, struct Moby *moby);
} GooSplashVtable;

typedef struct GooSplash {
    int unk_00;
    int unk_04;
    const GooSplashVtable *vtable; /* 0x08 */
    char pad_0C[0x50];
    int life;                   /* 0x5C */
    struct Moby *moby;          /* 0x60 */
} GooSplash;

extern GooSplash D_L03_003DB248[30];
extern int D_L03_00296D84;      /* number of active splashes */

static __inline__ int IsActive(const GooSplash *self)
{
    return self->life != 0;
}

void Update__13GooSplashType(void)
{
    unsigned int i;

    for (i = 0; i < 30; i++) {
        if (IsActive(&D_L03_003DB248[i])) {
            if (--D_L03_003DB248[i].life == 0) {
                D_L03_00296D84--;
                if (D_L03_003DB248[i].moby) {
                    GooSplash *splash = &D_L03_003DB248[i];

                    splash->vtable->detach((char *)splash + splash->vtable->detachDelta, splash->moby);
                }
            } else {
                GooSplash *splash = &D_L03_003DB248[i];

                splash->vtable->postAnim((char *)splash + splash->vtable->postAnimDelta, 0);
            }
        }
    }
}
