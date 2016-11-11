#pragma version(1)

#pragma rs java_package_name(com.android.rs.rsov.test)

float4 RS_KERNEL invert(float4 a) {
    return 1.0f - a;
}
