/* PowerupHealthVehicle_Update__FP4Mobyf -- 372 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a health pickup for vehicles for its current state. In its last state its particles fade out,
 * and the pickup is removed.
 */

typedef struct FadePart {
    char pad0[8];
    unsigned int color;
} FadePart;

typedef struct PowerupParams {
    FadePart *parts[5];
    char pad14[0x38];
    float fadeTimer;
} PowerupParams;

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
    char pad46[0xE];
    PowerupParams *params;
} Moby;

extern unsigned char g_PUHV_TestMe;
extern void PowerupHealthVehicle_PickupBang__FP4Moby(Moby *moby);
extern void PowerupHealthVehicle_UpdateInCrate__FP4Moby(Moby *moby);
extern void PowerupHealthVehicle_UpdateBounce__FP4Moby(Moby *moby);
extern void PowerupHealthVehicle_UpdateGoToPlayer__FP4Moby(Moby *moby);
extern void PowerupHealthVehicle_UpdateOnGround__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void PowerupHealthVehicle_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (g_PUHV_TestMe) {
        PowerupHealthVehicle_PickupBang__FP4Moby(moby);
        g_PUHV_TestMe = 0;
    }
    switch (moby->state) {
    case 6:
        PowerupHealthVehicle_UpdateInCrate__FP4Moby(moby);
        break;
    case 1:
        PowerupHealthVehicle_UpdateBounce__FP4Moby(moby);
        break;
    case 3:
        PowerupHealthVehicle_UpdateGoToPlayer__FP4Moby(moby);
        break;
    case 2:
        PowerupHealthVehicle_UpdateOnGround__FP4Moby(moby);
        break;
    case 5: {
        PowerupParams *params = moby->params;
        unsigned int alpha = (unsigned int)(params->fadeTimer / 25.0f * 128.0f);
        unsigned int i;

        for (i = 0; i < 5; i++) {
            if (params->parts[i] != 0)
                params->parts[i]->color = (alpha << 24) | (params->parts[i]->color & 0xFFFFFF);
        }
        params->fadeTimer -= 1.0f;
        if (params->fadeTimer <= 0.0f) {
            for (i = 0; i < 5; i++) {
                if (params->parts[i] != 0)
                    params->parts[i] = 0;
            }
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        break;
    }
    }
}
