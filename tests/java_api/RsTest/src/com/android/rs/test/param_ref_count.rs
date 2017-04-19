#include "shared.rsh"

rs_allocation gA;

static void init_gA() {
  rs_allocation alloc = rsCreateAllocation_int(100);
  gA = alloc;
}

static void foo(int a0, rs_allocation a1, float a2) {
  rs_allocation a = {};
  rsDebug("a1: ", a1.p);
  rsDebug("a: ", a.p);
  a1 = a;
  rsDebug("finished assigning a to a1", 2);
  rsDebug("a1: ", a1.p);
}

void entrypoint() {
  init_gA();
  rsDebug("created alloc", 1);

  rsDebug("gA: ", gA.p);
  foo(2, gA, 3.14f);

  rsDebug("finished calling foo", 3);

  rsDebug("gA: ", gA.p);

  if (!rsIsObject(gA) || rsAllocationGetDimX(gA)!=100) {
    rsDebug("Parameter reference counting test failed", -1);
    rsSendToClientBlocking(RS_MSG_TEST_FAILED);
  } else {
    rsDebug("Parameter reference counting test passed", 0);
    rsSendToClientBlocking(RS_MSG_TEST_PASSED);
  }
}
