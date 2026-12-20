/* Snowmobile_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the vehicle enemy base, destroys the three particle groups
 * held in the snowmobile sub-record and stops its crossfaded sound.
 */

extern void VehicleEnemy_Term__FP4Moby(void *self);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(void *xf, void *config);
extern char D_L08_001F0698[];

typedef struct SnowmobileGroup {
    char data[0x1C];
} SnowmobileGroup;

typedef struct SnowmobileSub {
    char pad00[0x98];
    SnowmobileGroup groups[3];  /* 0x98..0x104 */
} SnowmobileSub;

typedef struct SnowmobileMoby {
    char pad00[0x58];
    SnowmobileSub *sub;          /* 0x58 */
} SnowmobileMoby;

void Snowmobile_Term__FP4Moby(SnowmobileMoby *self)
{
    SnowmobileSub *s = self->sub;
    unsigned int i;

    VehicleEnemy_Term__FP4Moby(self);
    i = 0;
    do {
        PAR_DestroyGroup__FP9PAR_Group(s->groups[i].data);
        i++;
    } while (i < 3);
    SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig((char *)s + 0x104, D_L08_001F0698);
}
