/* Arena1CameraStand_GetPauseTime__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a random pause time in the range of 5.0 to 10.0 seconds.
 */
extern int rand(void);
static __inline__ float RandomFloat(float lo, float hi)
{
    float r = (float)rand() * 4.656612873077392578125e-10f;
    return lo + r * (hi - lo);
}
float Arena1CameraStand_GetPauseTime__Fv(void)
{
    return RandomFloat(5.0f, 10.0f);
}
