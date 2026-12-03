struct Cubic {
    float cubic, quadratic, linear, constant;
};

float MU_EvaluateCubic__FPC4VEC4f(const struct Cubic *polynomial, float t)
{
    float squared = t * t;
    return polynomial->cubic * squared * t
           + polynomial->quadratic * squared
           + polynomial->linear * t + polynomial->constant;
}
