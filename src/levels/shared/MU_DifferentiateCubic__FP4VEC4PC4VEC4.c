struct Cubic {
    float cubic, quadratic, linear, constant;
};

void MU_DifferentiateCubic__FP4VEC4PC4VEC4(
    struct Cubic *derivative, const struct Cubic *polynomial)
{
    derivative->cubic = 0.0f;
    derivative->quadratic = polynomial->cubic * 3.0f;
    derivative->linear = 2.0f * polynomial->quadratic;
    derivative->constant = polynomial->linear;
}
