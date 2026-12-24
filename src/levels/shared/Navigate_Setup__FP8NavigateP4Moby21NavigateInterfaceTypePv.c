/* Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a navigator: refuses a curve of the wrong kind, then stores the user data
 * and picks the interface functions of the requested type.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct Curve {
    char pad_00[0x14];
    unsigned short kind; /* 0x14 */
} Curve;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

/* The functions of one kind of navigation interface. */
typedef struct NavigateVTable {
    void *functions[6];
} NavigateVTable;

extern const NavigateVTable G_navigateVTable[];

int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *self, struct Moby *moby, int type, void *userData)
{
    if (self->curve != 0 && self->curve->kind != 2) {
        return 0;
    }
    self->userData = userData;
    self->unk_30 = 2;
    self->mode = 0;
    switch (type) {
    case 0:
        self->vtable = &G_navigateVTable[0];
        break;
    case 1:
        self->vtable = &G_navigateVTable[1];
        break;
    default:
        self->vtable = 0;
        break;
    }
    return 1;
}
