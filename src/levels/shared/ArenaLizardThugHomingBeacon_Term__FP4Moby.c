/* ArenaLizardThugHomingBeacon_Term__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the homing beacon: destroys its laser when it was on and sets off an
 * explosion at its position.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PAR_Group {
    char pad_00[0x14];
} PAR_Group;

typedef struct DustyLaserGroup {
    PAR_Group group;                /* 0x00 */
    char pad_14[8];
} DustyLaserGroup;

typedef struct HomingBeaconContent {
    char pad_00[0x24];
    DustyLaserGroup laser;          /* 0x24 */
} HomingBeaconContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HomingBeaconContent *content;   /* 0x58 */
} Moby;

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

void ArenaLizardThugHomingBeacon_Term__FP4Moby(Moby *self)
{
    HomingBeaconContent *content = self->content;

    if (self->mode == 3) {
        PAR_DestroyGroup__FP9PAR_Group(&content->laser.group);
    }
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->pos);
}
