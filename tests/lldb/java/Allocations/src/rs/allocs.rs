#pragma version(1)
#pragma rs java_package_name(com.android.rs.allocations)

// Kernel performs basic vector swizzle
uchar4 __attribute__((kernel)) swizzle_kernel(uchar4 in)
{
    return in.wzyx;
}

// Kernel squares every element in allocation
uint __attribute__((kernel)) square_kernel(ushort in)
{
    uint result = (uint)(in * in);
    return result;
}

// Kernel returns first 3 elements of a double4 incremented
double3 __attribute__((kernel)) add_half_kernel(double4 in)
{
    double3 result;
    result.x = in.x + 0.5;
    result.y = in.y + 0.5;
    result.z = in.z + 0.5;
    return result;
}
