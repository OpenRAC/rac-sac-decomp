/* Compute twice the projection onto the normal, then subtract the input. */

void VEC_Reflect__FP4VEC3PC4VEC3T1(float *out, const float *input, const float *normal)
{
    float projection = input[0] * normal[0] + input[1] * normal[1] + input[2] * normal[2];
    float scaledX;
    float normalY;
    float normalZ;

    projection += projection;
    scaledX = projection * normal[0];
    out[0] = scaledX;
    normalY = normal[1];
    out[1] = projection * normalY;
    normalZ = normal[2];
    out[2] = projection * normalZ;
    out[0] = scaledX - input[0];
    out[1] = projection * normalY - input[1];
    out[2] = projection * normalZ - input[2];
}
