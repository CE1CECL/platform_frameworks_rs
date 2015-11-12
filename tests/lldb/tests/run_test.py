#!/usr/bin/env python
'''This script will run one specific test'''
import sys
import atexit
import inspect
from threading import Timer
import os

import harness
from harness import util_constants
from harness.util_functions import load_py_module
from harness.util_lldb import UtilLLDB
from harness.exception import TestSuiteException

def test_pre_run(state):
    '''This function is called before a test is executed (setup)

    Args:
        state: Test suite state collection, instance of State.

    Returns:
        True if the pre_run step completed with out error.
        Currently the pre-run will launch the target test binary
        on the device and attach an lldb-server to it in platform
        mode.

    Raises:
        AssertionError: If an assertion fails.
    '''
    assert state.test_
    assert state.bundle_

    assert state.log_
    state.log_.writeln('running: {0}'.format(state.name_))

    target_name = state.test_.get_bundle_target()
    if target_name:
        state.pid_ = state.bundle_.launch(target_name)
        if not state.pid_:
            state.log_.writeln('unable to get pid of target')
            return False

    state.android_.launch_lldb_platform(state.device_port_)
    return True

def test_run(state):
    '''Execute a single test case

    Args:
        state: test suite state collection, instance of State

    Returns:
        True if the test case ran successfully and passed.
        False if the test case failed or suffered an error.

    Raises:
        AssertionError: If an assertion fails.
    '''
    assert state.lldb_
    assert state.lldb_module_
    assert state.test_

    if not state.test_.run(state.lldb_, state.pid_, state.lldb_module_):
        assert state.log_
        state.log_.log(state.test_.get_log())
        state.log_.writeln('test {0} failed'.format(state.name_))
        return False

    return True

def on_timeout():
    '''This is a callback function that will fire if a test takes
       longer then a threshold time to complete'''
    # pylint: disable=protected-access
    print util_constants.TIMEOUT_TOKEN
    sys.stdout.flush()
    # hard exit to force kill all threads that may block our exit
    os._exit(1)

def start_timeout():
    '''This function will start a timer that will act as a timeout
       killing this test session if a test becomes un-responsive

    Returns: The instance of the Timer class that was created
    '''
    timer = Timer(util_constants.TIMEOUT, on_timeout)
    timer.start()
    atexit.register(stop_timeout, timer)
    return timer

def stop_timeout(timer):
    '''This function will stop the timeout timer and kill its
    associated thread

    Args:
        timer: The Timer instance that is to be stopped
    '''
    if timer:
        timer.cancel()

def quit_test(num, timer):
    '''This function will safely quit the test, making sure the timeout thread
    is also killed

    Args:
        num: An integer specifying the exit status, 0 meaning
            "successful termination"
        timer: The current Timer instance
    '''
    stop_timeout(timer)
    sys.stdout.flush()
    sys.exit(num)

def execute_test(state, log):
    ''' Execute
    Args:
        state: The current State object
        log: The current Log object
    '''
    try:
        if not test_pre_run(state):
            raise TestSuiteException('test_pre_run() failed')
        if not test_run(state):
            raise TestSuiteException('test_run() failed')
        # output a generic pass token
        log.writeln(util_constants.PASS_TOKEN)
    except TestSuiteException as error:
        log.writeln(str(error))

    state.test_.post_run()

def main():
    '''Test runner entry point'''

    # re-open stdout with no buffering
    sys.stdout = os.fdopen(sys.stdout.fileno(), 'w', 0)

    # start the timeout counter
    timer = start_timeout()
    log = None

    try:
        # startup lldb and register teardown handler
        atexit.register(UtilLLDB.stop)
        UtilLLDB.start()

        # parse the command line
        if len(sys.argv) < 9:
            raise TestSuiteException(
                'Invalid number of arguments')

        assert (sys.argv[8] == 'True' or sys.argv[8] == 'False')

        args = dict(test_name=sys.argv[1],
                    log_file_path=sys.argv[2],
                    adb_path=sys.argv[3],
                    lldb_server_path=sys.argv[4],
                    aosp_product_path=sys.argv[5],
                    device_port=int(sys.argv[6]),
                    device=sys.argv[7],
                    print_to_stdout=sys.argv[8] == 'True')

        assert args

        # create utility classes
        log = harness.UtilLog(args['print_to_stdout'])
        assert log
        if not args['print_to_stdout']:
            log_path = args['log_file_path']
            log.open(log_path, False)

        android = harness.UtilAndroid(log,
                                      args['adb_path'],
                                      args['lldb_server_path'],
                                      args['device'])
        android.validate_device()
        bundle = harness.UtilBundle(android, args['aosp_product_path'], log)

        # check the requested test exists
        tests_dir = os.path.dirname(os.path.realpath(__file__))
        if args['test_name'] not in os.listdir(tests_dir):
            raise TestSuiteException(
                'unable to find test: {0}'.format(args['test_name']))

        test_module = load_py_module(os.path.join(tests_dir, args['test_name']))
        assert test_module

        test_class = 0
        for name, obj in inspect.getmembers(test_module):
            if (inspect.isclass(obj) and
                name is not "TestBase" and
                name is not "TestBaseRemote"):
                test_class = obj
                break

        assert test_class
        test_inst = test_class(args['device_port'], args['device'])
        assert test_inst

        # create an lldb instance
        lldb = UtilLLDB.create_debugger()

        # create state object to encapsulate instances
        state = type('State',
                     (object,),
                     dict(
                         log_=log,
                         android_=android,
                         bundle_=bundle,
                         lldb_=lldb,
                         lldb_module_=UtilLLDB.get_module(),
                         test_=test_inst,
                         pid_=None,
                         name_=args['test_name'],
                         device_port_=args['device_port'])
                     )

        # execute the test case
        execute_test(state, log)
        # tear down the lldb instance
        UtilLLDB.destroy_debugger(lldb)
        quit_test(0, timer)

    except AssertionError:
        print 'Internal test suite error'
        quit_test(1, timer)

    except TestSuiteException as error:
        if log:
            log.write(str(error))
        else:
            print str(error)
        quit_test(2, timer)

    # use a global exception handler to be sure that we will
    # exit safely and correctly
    except:
        quit_test(3, timer)

# execution trampoline
if __name__ == '__main__':
    main()
