/* AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a splash actor from the troupe, constructs it and starts it at the
 * given matrix.
 */

typedef struct AcidFoodSplash {
    struct AcidFoodSplash *next;    /* 0x00 */
    struct AcidFoodSplash *prev;    /* 0x04 */
    void *vtbl;                     /* 0x08 */
    char pad_0C[0xC8];
    int unk_D4;                     /* 0xD4 */
} AcidFoodSplash;

struct ACTOR_Troupe;
struct MATRIX4;
struct AcidFoodSplashConfig;

extern struct ACTOR_Troupe D_L03_003DDEA8;
extern char _vt$14AcidFoodSplash[];

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, struct ACTOR_Troupe *troupe, int count);
extern void Spawn__14AcidFoodSplashP7MATRIX4PC20AcidFoodSplashConfig(AcidFoodSplash *self, struct MATRIX4 *matrix, const struct AcidFoodSplashConfig *config);

static __inline__ AcidFoodSplash *Construct(AcidFoodSplash *self)
{
    if (self != 0) {
        self->next = 0;
        self->prev = 0;
        self->vtbl = _vt$14AcidFoodSplash;
        self->unk_D4 = 0;
    }
    return self;
}

void AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(struct MATRIX4 *matrix, const struct AcidFoodSplashConfig *config)
{
    int ok = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L03_003DDEA8, 1);

    if (ok)
        Spawn__14AcidFoodSplashP7MATRIX4PC20AcidFoodSplashConfig(Construct(memory), matrix, config);
}
