/* CanActivate__17Amoeboid_SpewBaby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The amoeboid may spew a baby when its alert state is 3, the line of sight from
 * a fixed offset is clear and the common projectile state allows it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AmoeboidData {
    char pad_00[0x50];
    int alertState;                 /* 0x50 */
} AmoeboidData;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidData *data;             /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Amoeboid_SpewBaby {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Amoeboid_SpewBaby;

extern const VEC3 D_L16_002B6F60;
extern int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(Moby *moby, const VEC3 *offset, int flag);
extern int CanActivate__22FireProjectileWithTurn(Amoeboid_SpewBaby *self);

/* Truth value as the state methods hand it on. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanFire(Amoeboid_SpewBaby *self)
{
    Bool result;

    result.value = CanActivate__22FireProjectileWithTurn(self) != 0;
    return result;
}

int CanActivate__17Amoeboid_SpewBaby(Amoeboid_SpewBaby *self)
{
    Moby *moby = self->machine->moby;
    Bool canSpew;

    canSpew.value = 0;
    if (moby->data->alertState == 3 && BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(moby, &D_L16_002B6F60, 1)) {
        canSpew = CanFire(self);
    }
    return canSpew.value;
}
