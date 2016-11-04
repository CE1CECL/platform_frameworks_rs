#pragma rs java_package_name(com.android.rs.lldbreductiontest)
#pragma version(1)
#pragma rs reduce(find_min_user_type) initializer(find_min_user_type_init) \
    accumulator(find_min_user_type_accum)                                  \
        outconverter(find_min_user_type_outc)                              \
            combiner(find_min_user_type_comb)

#define RSTESTS_USER_COMBINER
#include "reduce_common.rsh"
