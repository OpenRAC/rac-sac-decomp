/* Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration, the shared data and the options of the state.
 */

typedef struct AlertSuspicious {
    char pad_00[0xC];
    const void *config; /* 0x0C */
    void *data; /* 0x10 */
    void *navigate; /* 0x14 */
    void *moby; /* 0x18 */
    unsigned char *field_1C; /* 0x1C */
    unsigned char field_20; /* 0x20 */
} AlertSuspicious;

void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(
    AlertSuspicious *self,
    const void *config,
    void *data,
    void *navigate,
    void *moby,
    unsigned char *arg5,
    int arg6)
{
    self->config = config;
    self->data = data;
    self->navigate = navigate;
    self->field_20 = arg6;
    self->moby = moby;
    self->field_1C = arg5;
}
