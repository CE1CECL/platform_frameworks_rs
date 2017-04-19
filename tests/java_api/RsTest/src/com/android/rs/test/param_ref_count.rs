#include "shared.rsh"

static void foo(int a0, rs_allocation a1, float a2) {
  rs_allocation a = {};
  a1 = a;
  rsDebug("finished assigning a to a1", 2);
}

void entrypoint() {
  rs_allocation alloc = rsCreateAllocation_int(100);
  rsDebug("created alloc", 1);

  foo(2, alloc, 3.14f);

  rsDebug("finished calling foo", 3);

  if (!rsIsObject(alloc) || rsAllocationGetDimX(alloc)!=100) {
    rsDebug("Parameter reference counting test failed", -1);
    rsSendToClientBlocking(RS_MSG_TEST_FAILED);
  } else {
    rsDebug("Parameter reference counting test passed", 0);
    rsSendToClientBlocking(RS_MSG_TEST_PASSED);
  }
}
