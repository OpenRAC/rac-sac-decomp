/* SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the dust and the two lines of the beam between its start and end points and
 * keeps the configuration of the burst at its end.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params {
    char pad_00[0x14];
} Line_Params;

typedef struct DustyLaserGroup {
    char pad_00[0x1C];
} DustyLaserGroup;

typedef struct DustyLaserConfig DustyLaserConfig;
typedef struct SecurityLaserEndBurstConfig SecurityLaserEndBurstConfig;

typedef struct SecurityLaserBeamConfig {
    Line_Params lines[2];       /* 0x00 */
} SecurityLaserBeamConfig;

typedef struct SecurityLaserBeam {
    Line_Group lines[2];        /* 0x00 */
    VEC3 start;                 /* 0xC0 */
    VEC3 end;                   /* 0xCC */
    DustyLaserGroup dust;       /* 0xD8 */
    const SecurityLaserEndBurstConfig *burst;   /* 0xF4 */
} SecurityLaserBeam;

extern int D_L01_0026CEFC;
extern int D_L01_0026CF00;
extern int D_L01_0026CF04;
extern void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(DustyLaserGroup *group, const DustyLaserConfig *config, int count);
extern void DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(DustyLaserGroup *group, const VEC3 *start, const VEC3 *end);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *group, int count, const VEC3 *start, const VEC3 *end, const Line_Params *params);

void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(SecurityLaserBeam *self, const DustyLaserConfig *dust, const SecurityLaserBeamConfig *config, const SecurityLaserEndBurstConfig *burst)
{
    DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(&self->dust, dust, D_L01_0026CF04);
    DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(&self->dust, &self->start, &self->end);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&self->lines[0], D_L01_0026CEFC, &self->start, &self->end, &config->lines[0]);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&self->lines[1], D_L01_0026CF00, &self->start, &self->end, &config->lines[1]);
    self->burst = burst;
}
