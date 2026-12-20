/* DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the laser group's PAR group for the given count, then stores the
 * config pointer and clears the two state bytes.
 */

typedef struct {
    char pad_00[0x14];
    const void *config;         /* 0x14 */
    unsigned char flag18;       /* 0x18 */
    unsigned char flag19;       /* 0x19 */
} DustyLaserGroup;

typedef struct {
    int pad_00;
} DustyLaserConfig;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);

void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(DustyLaserGroup *self,
                                                                     const DustyLaserConfig *config,
                                                                     int count)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(self, count, 0);
    self->config = config;
    self->flag18 = 0;
    self->flag19 = 0;
}
