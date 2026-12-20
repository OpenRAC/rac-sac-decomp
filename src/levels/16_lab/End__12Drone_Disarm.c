/* End__12Drone_Disarm -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the base play-animation turn state, then stores 1.0f into the float
 * field of the drone's attached record.
 */

extern void Begin__12PlayAnimTurn(void *self);

void End__12Drone_Disarm(void *self)
{
    char *actor;
    char *record;
    char *data;

    Begin__12PlayAnimTurn(self);
    actor = *(char **)((char *)self + 0x4);
    record = *(char **)(actor + 0x10);
    data = *(char **)(record + 0x48);
    *(float *)(data + 0x10) = 1.0f;
}
