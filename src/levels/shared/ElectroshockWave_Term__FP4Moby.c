/* ElectroshockWave_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the nineteen particle groups held in the moby's instance data.
 */
typedef struct PAR_Group {
    char data[0x1C];
} PAR_Group;

typedef struct {
    char pad_00[0x30];
    PAR_Group groups[0x13]; /* 0x30 */
} Vars;

typedef struct Moby {
    char pad_00[0x58];
    Vars *vars; /* 0x58 */
} Moby;

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);

void ElectroshockWave_Term__FP4Moby(Moby *self)
{
    Vars *s;
    unsigned int i;

    s = self->vars;
    for (i = 0; i < 0x13; i++)
        PAR_DestroyGroup__FP9PAR_Group(&s->groups[i]);
}
