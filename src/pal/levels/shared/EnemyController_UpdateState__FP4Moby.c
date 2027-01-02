/* EnemyController_UpdateState__FP4Moby -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tracks whether the hero is inside any of up to three trigger volumes,
 * switches between fading in and out after a short delay, steps the fade
 * and tints all attached parts.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16CE68.c.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Part {
    char pad_00[0x68];
    unsigned int tint_68;
} Part;

typedef struct Slot {
    Part *part_00;
    char pad_04[0x1C];
} Slot;

typedef struct Content {
    Slot slots_000[12];
    char pad_180[0x18];
    unsigned char delay_198;
} Content;

typedef struct Links {
    void *a;
    void *b;
    void *c;
} Links;

typedef struct Player {
    char pad_00[0x30];
    Vec3 pos_30;
} Player;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char state_45;
    char pad_46[0xE];
    Links *links_54;
    Content *node_58;
    char pad_5C[0x14];
    float fade_70;
} Moby;

extern Player *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(void *trigger, Vec3 *point);
extern void EnemyController_GoToFadedIn__FP4Moby(Moby *o);
extern void EnemyController_GoToFadedOut__FP4Moby(Moby *o);
extern void EnemyController_SetFlags__FP22EnemyControllerContentbT1(Content *c, int a, int b);

void EnemyController_UpdateState__FP4Moby(Moby *o)
{
    Links *l;
    Content *n;
    int in;
    unsigned int i;
    unsigned int c;

    l = o->links_54;
    n = o->node_58;
    if (l->a == 0) {
        return;
    }
    in = TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(l->a, &g_pActivePlayer->pos_30);
    if (in == 0 && l->b != 0) {
        in = TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(l->b, &g_pActivePlayer->pos_30);
        if (in == 0 && l->c != 0) {
            in = TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(l->c, &g_pActivePlayer->pos_30);
        }
    }
    if (o->state_45 == 0) {
        if (in != 0) {
            EnemyController_GoToFadedIn__FP4Moby(o);
        } else {
            EnemyController_GoToFadedOut__FP4Moby(o);
        }
        return;
    }
    if (in != 0) {
        if (o->state_45 == 2 || o->state_45 == 4) {
            if (++n->delay_198 >= 25) {
                o->state_45 = 3;
                EnemyController_SetFlags__FP22EnemyControllerContentbT1(n, 0, 1);
                n->delay_198 = 0;
            }
        } else {
            n->delay_198 = 0;
        }
    } else {
        if (o->state_45 == 1 || o->state_45 == 3) {
            if (++n->delay_198 >= 25) {
                o->state_45 = 4;
                EnemyController_SetFlags__FP22EnemyControllerContentbT1(n, 0, 1);
                n->delay_198 = 0;
            }
        } else {
            n->delay_198 = 0;
        }
    }
    if (o->state_45 == 3) {
        o->fade_70 = o->fade_70 + 255.0f * (1.0f / 25.0f);
        if (o->fade_70 >= 255.0f) {
            EnemyController_GoToFadedIn__FP4Moby(o);
        }
    } else if (o->state_45 == 4) {
        o->fade_70 = o->fade_70 - 255.0f * (1.0f / 25.0f);
        if (o->fade_70 <= 0.0f) {
            EnemyController_GoToFadedOut__FP4Moby(o);
        }
    }
    if ((unsigned int)(o->state_45 - 3) < 2) {
        c = ((int)(o->fade_70 + 0.5f) << 24) | 0xFFFFFF;
        for (i = 0; i < 12; i++) {
            if (n->slots_000[i].part_00 != 0) {
                n->slots_000[i].part_00->tint_68 = c;
            }
        }
    }
}
