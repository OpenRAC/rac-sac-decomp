/* CameraHint_Update__FP4Mobyf -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame state handler for a camera hint moby: it starts up on the active
 * player, runs the checks of the current state and probes the linked triggers.
 *
 * Adapted from rac5-sm-decomp src/levels/05_medical_outpost/LEVEL_05_152088.c.
 */

typedef struct CamHintTgt {
    char pad_00[0x30];
} CamHintTgt;

typedef struct CamHintInfo {
    CamHintTgt *t_00;
    CamHintTgt *t_04;
    char pad_08[4];
    CamHintTgt *t_0c;
    char pad_10[4];
    CamHintTgt *t_14;
    char pad_18[0x1F - 0x18];
    unsigned char b_1f;
    char pad_20[6];
    unsigned char b_26;
    char pad_27;
    unsigned char b_28;
} CamHintInfo;

typedef struct CamHintObj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x54 - 0x46];
    CamHintInfo *info;
} CamHintObj;

extern char *g_pActivePlayer;
extern int CameraHint_ShouldActivate__FP4Moby(CamHintObj *o);
extern void CameraHint_ActivateHint__FP4Moby(CamHintObj *o);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int index);
extern int GU_CameraHint__FPC4VEC3PifP6PLAYER(void *pos, int *arg, float f, void *player);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(void *trigger, void *point);
extern void MOBY_DestroyMoby__FP4MobybN21(void *o, int a, int b, int c);

void CameraHint_Update__FP4Mobyf(CamHintObj *o, float unused)
{
    CamHintInfo *s;

    s = o->info;
    if (o->state == 0) {
        if (s->t_04 == 0) {
            s->t_04 = *(CamHintTgt **)(g_pActivePlayer + 0x260);
        }
        o->state = 1;
    }
    if (o->state == 1) {
        if (CameraHint_ShouldActivate__FP4Moby(o)) {
            CameraHint_ActivateHint__FP4Moby(o);
        }
    } else if (o->state == 2) {
        if (s->b_1f != 0) {
            if (CameraHint_ShouldActivate__FP4Moby(o) == 0) {
                o->state = 3;
                return;
            }
        }
        if (s->b_26 != 0) {
            if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x300) {
                o->state = 3;
            }
        }
        if (GU_CameraHint__FPC4VEC3PifP6PLAYER((char *)s->t_00 + 0x30, (int *)((char *)s + 0x18), 30.0f, 0)) {
            o->state = 3;
        }
    } else if (o->state == 3) {
        if (s->b_28 != 0) {
            MOBY_DestroyMoby__FP4MobybN21(o, 1, 1, 1);
            return;
        }
        if (s->t_14 != 0) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(s->t_14, (char *)s->t_04 + 0x30)) {
                o->state = 1;
            }
        }
    }
    if (s->t_0c != 0) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(s->t_0c, (char *)s->t_04 + 0x30)) {
            MOBY_DestroyMoby__FP4MobybN21(o, 1, 1, 1);
        }
    }
}
