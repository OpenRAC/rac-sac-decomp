/* SpaceLemon_UpdateType__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops a new space lemon from a free trigger every ten seconds while the kudzu
 * eye allows it and a moby is left.
 */

struct Trigger;

typedef struct {
    char pad_00[0x3C];
    unsigned int numMobys;      /* 0x3C */
    char pad_40[0xC];
    unsigned short numActive;   /* 0x4C */
} MobyType;

extern int KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(int attack, int index);
extern struct Trigger *KudzuEye_GetLemonTrigger__Fv(void);
extern int SpaceLemon_Spawn__FP7Trigger(struct Trigger *trigger);
extern void KudzuEye_ReleaseLemonTrigger__FP7Trigger(struct Trigger *trigger);
extern float D_L23_0020CB88;

void SpaceLemon_UpdateType__FP8MobyType(MobyType *type)
{
    if (KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(4, -1) && type->numActive < type->numMobys) {
        D_L23_0020CB88 += 1.0f / 25.0f;
        if (D_L23_0020CB88 >= 10.0f) {
            struct Trigger *trigger = KudzuEye_GetLemonTrigger__Fv();

            if (trigger != 0) {
                if (SpaceLemon_Spawn__FP7Trigger(trigger)) {
                    D_L23_0020CB88 = 0.0f;
                } else {
                    KudzuEye_ReleaseLemonTrigger__FP7Trigger(trigger);
                }
            }
        }
    }
}
