/* Lvl07VaultDoor_EnemiesInActiveArea__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether any enemy of the kinds selected in the door's parameters
 * stands inside the door's trigger.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    void *params;           /* 0x54 */
    char pad_58[0x64 - 0x58];
    unsigned int flags;     /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct {
    void *trigger;          /* 0x00 */
    char pad_04[0x10];
    unsigned char checkA;   /* 0x14 */
    unsigned char checkB;   /* 0x15 */
    unsigned char checkC;   /* 0x16 */
    unsigned char checkD;   /* 0x17 */
} VaultDoorParams;

extern Moby *D_L19_00278790;
extern Moby *D_L19_00278794;
extern Moby *D_L19_00278798;
extern Moby *D_L19_0027879C;
extern Moby *D_L19_002787A0;
extern Moby *D_L19_002787A4;
extern Moby *D_L19_002787A8;
extern Moby *D_L19_002787AC;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);

int Lvl07VaultDoor_EnemiesInActiveArea__FP4Moby(Moby *self)
{
    VaultDoorParams *params = self->params;
    Moby *enemy;

    if (params->checkA) {
        for (enemy = D_L19_00278790; enemy != D_L19_00278794; enemy++) {
            if ((self->flags & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &enemy->pos)) {
                return 1;
            }
        }
    }

    if (params->checkB) {
        for (enemy = D_L19_00278798; enemy != D_L19_0027879C; enemy++) {
            if ((self->flags & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &enemy->pos)) {
                return 1;
            }
        }
    }

    if (params->checkC) {
        for (enemy = D_L19_002787A0; enemy != D_L19_002787A4; enemy++) {
            if ((self->flags & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &enemy->pos)) {
                return 1;
            }
        }
    }

    if (params->checkD) {
        for (enemy = D_L19_002787A8; enemy != D_L19_002787AC; enemy++) {
            if ((self->flags & 1) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &enemy->pos)) {
                return 1;
            }
        }
    }
    return 0;
}
