/* CanActivate__18StaticMidge_Static -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the static attack when its cooldown has run out, the midge is alerted
 * and its target is in range; starts the cooldown of the current difficulty.
 */

typedef struct AlertInfo {
    char pad_00[0x10];
    int level;                  /* 0x10 */
} AlertInfo;

typedef struct AlertOwner {
    AlertInfo *info;            /* 0x00 */
} AlertOwner;

typedef struct StaticMidge_Static {
    char pad_00[0x14];
    AlertOwner *alert;          /* 0x14 */
    int *mode;                  /* 0x18 */
    char pad_1C[0x18];
    float cooldown;             /* 0x34 */
} StaticMidge_Static;

extern float D_L19_002BC418[];  /* cooldown by difficulty */
extern int LEVEL_GetDifficulty__Fv(void);

int CanActivate__18StaticMidge_Static(StaticMidge_Static *self)
{
    if (self->cooldown == 0.0f && self->alert->info->level == 3 && *self->mode == 2) {
        self->cooldown = D_L19_002BC418[LEVEL_GetDifficulty__Fv()];
        return 1;
    }
    return 0;
}
