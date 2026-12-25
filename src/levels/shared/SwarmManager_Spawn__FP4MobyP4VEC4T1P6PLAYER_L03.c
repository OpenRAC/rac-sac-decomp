/* SwarmManager_Spawn__FP4MobyP4VEC4T1P6PLAYER -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a swarm for a hive, unless two of them exist already, and releases
 * its bees.  Returns 0 when no swarm was made.  The player is not used.
 */

typedef struct Moby Moby;

typedef struct {
    int value;                  /* 0x00 */
    char pad_04[0x10];
} SwarmSlot;                    /* 0x14 */

typedef struct {
    void *owner;                /* 0x00 */
    SwarmSlot slot[7];          /* 0x04 */
    Moby *bee[7];               /* 0x90 */
    unsigned int nextBee;       /* 0xAC */
    Moby *hive;                 /* 0xB0 */
    unsigned char dead[7];      /* 0xB4 */
    char pad_BB[0x5];
    unsigned int queen;         /* 0xC0 */
} SwarmState;

struct Moby {
    char pad_00[0x58];
    SwarmState *state;          /* 0x58 */
};

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct PLAYER PLAYER;

typedef struct {
    unsigned int count;
} SwarmCount;

extern SwarmCount D_L03_002966B4;
extern const MATRIX4 g_identityMatrix;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern int SwarmManager_Respawn__FP4MobyT0P4VEC4T2(Moby *hive, Moby *swarm, VEC4 *pos, VEC4 *target);

int SwarmManager_Spawn__FP4MobyP4VEC4T1P6PLAYER(Moby *hive, VEC4 *pos, VEC4 *target, PLAYER *player)
{
    if (D_L03_002966B4.count != 2) {
        Moby *swarm = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xA6FC50BB, 0xA6FC50BB, &g_identityMatrix, 0);

        if (swarm != 0) {
            SwarmState *state;

            D_L03_002966B4.count++;
            state = swarm->state;
            state->owner = MOBY_GetOwner__FPC4Moby(hive);
            return SwarmManager_Respawn__FP4MobyT0P4VEC4T2(hive, swarm, pos, target);
        }
    }
    return 0;
}
