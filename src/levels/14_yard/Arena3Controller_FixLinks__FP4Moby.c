/* Arena3Controller_FixLinks__FP4Moby -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the arena controller to the other objects and numbers
 * the spawner of every wave.
 */

typedef struct Moby Moby;

/* The objects of the arena, linked in the editor. */
typedef struct Arena3ControllerParams {
    Moby *field_00[8];                      /* 0x00 */
    Moby *field_20[8];                      /* 0x20 */
    Moby *field_40[6];                      /* 0x40 */
    Moby *flippyFloors[4];                  /* 0x58 */
    Moby *cannons[2];                       /* 0x68 */
    Moby *firstTurret;                      /* 0x70 */
    Moby *secondTurret;                     /* 0x74 */
    Moby *field_78;                         /* 0x78 */
    Moby *waves[3];                         /* 0x7C */
} Arena3ControllerParams;

struct Moby {
    char pad_00[0x54];
    Arena3ControllerParams *params;         /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(Moby **link, int allowMissing);
extern void ArenaWave_SetSpawner__FP4Mobyi(Moby *self, int spawner);

static __inline__ void InitLink(Moby **link)
{
    MOBY_InitMobyLink__FP8MobyLinkb(link, 0);
}

void Arena3Controller_FixLinks__FP4Moby(Moby *self)
{
    Arena3ControllerParams *params = self->params;

    InitLink(&params->firstTurret);
    InitLink(&params->secondTurret);
    {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            InitLink(&params->field_00[i]);
            InitLink(&params->field_20[i]);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            InitLink(&params->field_40[i]);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 4; i++) {
            InitLink(&params->flippyFloors[i]);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            InitLink(&params->cannons[i]);
        }
    }
    InitLink(&params->field_78);
    {
        int wave;

        for (wave = 0; wave < 3; wave++) {
            InitLink(&params->waves[wave]);
            ArenaWave_SetSpawner__FP4Mobyi(params->waves[wave], wave);
        }
    }
}
