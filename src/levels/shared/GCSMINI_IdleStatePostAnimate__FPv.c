/* Adapted from the measured sibling routine GCSMINI_EvadeStatePostAnimate__FPv. */

struct Obj;

extern float D_L24_003A2EC8[];
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GCSMINI_Shoot__FP13GCSMINI_ActorPC4VEC3(struct Obj *o, float *target);

void GCSMINI_IdleStatePostAnimate__FPv(char *object)
{
    char *owner;
    float *target;
    float f;

    owner = *(char **)(object + 0x254);
    if (*(float *)(object + 8) <= 0.0f) {
        target = D_L24_003A2EC8;
        f = MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
        *(float *)(object + 8) = *(float *)(object + 8) + *(float *)(owner + 0x78) * f;
        GCSMINI_Shoot__FP13GCSMINI_ActorPC4VEC3((struct Obj *)object, target);
    }
}
