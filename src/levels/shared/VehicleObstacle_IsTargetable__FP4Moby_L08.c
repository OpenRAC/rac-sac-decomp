/* VehicleObstacle_IsTargetable__FP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides whether a vehicle obstacle can be targeted: a table lookup by the
 * moby's type byte, a fake-breakable check when that entry is empty, then a
 * key match against a fixed set of values.
 */

typedef struct VehicleObstacleKeyRef {
    char pad_00[0x0C];
    unsigned int *key_0C;       /* 0x0C */
} VehicleObstacleKeyRef;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char type_44;      /* 0x44 */
    char pad_45[0x58 - 0x45];
    VehicleObstacleKeyRef *ref_58; /* 0x58 */
} Moby;

extern int *D_L08_001F06E8;
extern int VehicleObstacle_IsFakeBreakable__FP4Moby(Moby *self);

int VehicleObstacle_IsTargetable__FP4Moby(Moby *self)
{
    unsigned int key = *self->ref_58->key_0C;

    if (D_L08_001F06E8[self->type_44] == 0) {
        if (!VehicleObstacle_IsFakeBreakable__FP4Moby(self)) {
            return 0;
        }
    }

    switch (key) {
    case 0x2A717B21:
    case 0x1A145E65:
    case 0x09ABCB5C:
    case 0x0F0B1AD6:
    case 0x21BD28EC:
    case 0x1BB29D4E:
    case 0x2580AB61:
    case 0x831D0FDF:
    case 0x4488F091:
    case 0x41049A83:
    case 0x61C6B59D:
    case 0xB680F34B:
    case 0x9980C819:
    case 0xFDFD38B9:
        return 0;
    default:
        return 1;
    }
}
