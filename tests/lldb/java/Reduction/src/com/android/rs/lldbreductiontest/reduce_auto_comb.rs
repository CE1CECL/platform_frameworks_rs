#pragma rs java_package_name(com.android.rs.lldbreductiontest)
#pragma version(1)
#pragma rs reduce(find_min_user_type_auto_comb)                                \
    initializer(find_min_user_type_init) accumulator(find_min_user_type_accum) \
        outconverter(find_min_user_type_outc)                                  \

#include "reduce_common.rsh"
