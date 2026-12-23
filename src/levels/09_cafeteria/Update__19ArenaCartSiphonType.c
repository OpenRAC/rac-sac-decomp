/* Update__19ArenaCartSiphonType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the active siphons, updating each one until its time is over.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)(void *self, int arg);
} VMethod;

typedef struct SiphonVtbl {
    VMethod method_00;
    VMethod update;             /* 0x08 */
    VMethod method_10;          /* 0x10 */
    VMethod method_18;
    VMethod method_20;          /* 0x20 */
} SiphonVtbl;

typedef struct ArenaCartSiphon {
    char pad_00[8];
    const SiphonVtbl *vtbl;     /* 0x08 */
    char pad_0C[0x60];
    int timer;                  /* 0x6C */
    int mode;                   /* 0x70 */
} ArenaCartSiphon;

extern ArenaCartSiphon D_L09_003D8A98[7];

#define CALL(object, method, arg) \
    (object)->vtbl->method.func((char *)(object) + (object)->vtbl->method.delta, arg)

typedef struct SiphonEffects {
    int alive;                  /* 0x00 */
} SiphonEffects;

extern SiphonEffects D_L09_00294EE4;

static __inline__ int IsActive(const ArenaCartSiphon *siphon)
{
    return siphon->timer != 0;
}

void Update__19ArenaCartSiphonType(void)
{
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (IsActive(&D_L09_003D8A98[i])) {
            if (--D_L09_003D8A98[i].timer == 0)
                D_L09_00294EE4.alive--;
            else {
                ArenaCartSiphon *siphon = &D_L09_003D8A98[i];

                CALL(siphon, update, 0);
            }
        }
    }
}
