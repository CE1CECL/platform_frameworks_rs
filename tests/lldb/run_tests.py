#!/usr/bin/python2.7
'''Main test suite execution script'''
import argparse
import inspect
import os
import signal
import subprocess
import sys
import xml.etree.ElementTree as ET

from config import Config
from tests.harness import util_constants
from tests.harness import TestSuiteException
from tests.harness import UtilAndroid
from tests.harness import UtilBundle
from tests.harness import UtilLog
from tests.harness.util_functions import load_py_module


def parse_args():
    '''Parse the command line arguments

    Returns:
        A namespace object that contains the options specified to run_tests
        on the command line.'''

    parser = argparse.ArgumentParser(description='Run the test suite.')

    run_tests_dir = os.path.dirname(os.path.realpath(__file__))

    parser.add_argument('--config', '-c',
                        metavar='path',
                        help='the path to a custom config file')
    parser.add_argument('--device', '-d',
                        help='Specify the device id of the device to run on')
    parser.add_argument('--test', '-t',
                        metavar='path',
                        help='a specific test to run')
    parser.add_argument('--no-install', '-n',
                        action='store_true',
                        default=False,
                        help='stop the test suite installing apks to device',
                        dest='noinstall')
    parser.add_argument('--print-to-stdout',
                        action='store_true',
                        default=False,
                        help='print all logging information to standard out',
                        dest='print_to_stdout')

    # Get the properties of the Config class and add a command line argument
    # for each.
    this_module = sys.modules[__name__]
    for member_name, member_obj in inspect.getmembers(Config):
        if (inspect.isdatadescriptor(member_obj) and
            member_name is not '__weakref__'):
            setattr(this_module, member_name, "")

            parser.add_argument('--' + member_name,
                                help=member_obj.__doc__,
                                dest=member_name)

    return parser.parse_args()


def choice(first_choice, second_choice):
    ''' Return one of two values, the first if it is not None,
    otherwise the second.

    Args:
        first_choice: The first choice value
        second_choice: The alternative value

    Returns:
        The first argument if it is not None, and the second otherwise
    '''
    return first_choice if first_choice else second_choice


class State(object):
    '''This class manages all objects required by the test suite'''

    # pylint: disable=too-many-instance-attributes
    # Since this is a state class many attributes are expected.

    def __init__(self):
        '''State constructor

        Raises:
            TestSuiteException: When unable to load config file

            AssertionError: When assertions fail
        '''

        # Parse the command line options
        args = parse_args()

        # create a config instance
        if args.config:
            # use the user supplied
            config = State.load_user_configuration(args.config)
        else:
            # use the default configuration
            config = Config()

        # Allow any of the command line arguments to override the
        # values in the config file.
        self.adb_path_ = choice(args.adb_path, config.adb_path)

        self.host_port_ = choice(args.host_port, config.host_port)

        self.device_port_ = choice(args.device_port, config.device_port)

        self.lldb_server_path_ = choice(args.lldb_server_path,
                                        config.lldb_server_path)

        self.aosp_product_path_ = choice(args.aosp_product_path,
                                         config.aosp_product_path)

        self.log_file_path_ = choice(args.log_file_path, config.log_file_path)

        self.results_file_path_ = choice(args.results_file_path,
                                         config.results_file_path)

        self.lldb_path_ = choice(args.lldb_path, config.lldb_path)
        self.installabi_ = choice(args.abi, config.abi)
        self.print_to_stdout_ = args.print_to_stdout;

        # create result array
        self.results_ = dict()
        self.single_test_ = args.test

        # create a log
        self.log_ = UtilLog(args.print_to_stdout)
        assert self.log_
        if not args.print_to_stdout:
            self.log_.open(self.log_file_path_, True)

        # create a results file
        self.results_file_ = UtilLog(False)
        assert self.results_file_
        self.results_file_.open(self.results_file_path_, True)

        self.device_ = args.device

        # create an android helper object
        self.android_ = UtilAndroid(self.log_,
                                    self.adb_path_,
                                    self.lldb_server_path_,
                                    self.device_)
        assert self.android_

        # create a test bundle
        self.bundle_ = UtilBundle(self.android_,
                                  self.aosp_product_path_,
                                  self.log_)
        assert self.bundle_

        # save the no pushing option
        assert type(args.noinstall) is bool
        self.noinstall_ = args.noinstall
        if self.noinstall_ and self.installabi_:
            self.log_.writeln('[WARNING] the option --abi is ignored due to '
                              '--no-install option')

    def get_log(self):
        '''Return the test suite log instance

        Returns:
            The log class, instance of UtilLog
        '''
        assert self.log_
        return self.log_

    def get_android(self):
        '''Return the android ADB helper instance

        Returns:
            The android ADB helper, instance of UtilAndroid
        '''
        assert self.android_
        return self.android_

    def get_bundle(self):
        '''Return the test executable bundle

        Returns:
            The test exectable collection, instance of UtilBundle
        '''
        return self.bundle_

    def add_result(self, name, result):
        '''Add a test result to the collection

        Args:
            name:   String name of the test that has executed
            result: result: String result of the test, "pass", "fail", "error"
        '''
        self.results_[name] = result

    def get_single_test(self):
        '''Get the name of the single test to run.

        Returns:
            A string that is the name of the python file containing the test
            to be run. If all tests are to be run this returns None.
        '''
        return self.single_test_

    @staticmethod
    def load_user_configuration(path):
        '''Instantiate the Config class found in the module in the given path.
        If no suitable class is available, it raises a TestSuiteException

        Args:
            path: String location of the module

        Returns:
            an instance of the Config class, defined in the module

        Raises:
            TestSuiteException: when unable to import the module or when a
                subclass of Config is not found inside it
        '''

        # load the module
        config_module = load_py_module(path)
        if not config_module:
            raise TestSuiteException('Unable to import the module from "%s"'
                                     % (path))

        # look for a subclass of Config
        for name, value in inspect.getmembers(config_module):
            if inspect.isclass(value) and name != 'Config' \
                    and issubclass(value, Config):
                # that's our candidate
                return value()

        # otherwise there are no valid candidates
        raise TestSuiteException('The provided user configuration is not '
                                 'valid. The module must define a subclass '
                                 'of Config')


def run_test(state, name):
    '''Execute a single test case

    Args:
        state: Test suite state collection, instance of State
        name: String file name of the test to execute

    Returns:
        True if the specific test was executed till it returned.
        False if an error halted test execution.

    Raises:
        AssertionError: When assertion fails
    '''
    assert type(name) is str

    state.log_.write('running {0}: '.format(name))
    # Close the log to allow the test to open and write to it.
    state.log_.close()

    run_tests_dir = os.path.dirname(os.path.realpath(__file__))
    run_test_path = run_tests_dir + '/tests/run_test.py'

    params = ['python2.7',
              run_test_path,
              name,
              state.log_file_path_,
              state.adb_path_,
              state.lldb_server_path_,
              state.aosp_product_path_,
              str(state.device_port_),
              state.android_.get_device_id(),
              str(state.print_to_stdout_)]

    proc = subprocess.Popen(params,
                            stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE)
    if not proc:
        return False
    (stdout, stderr) = proc.communicate()

    state.log_.reopen()

    if stdout:
        if stdout.find(util_constants.PASS_TOKEN) >= 0:
            state.add_result(name, 'pass')
            state.log_.writeln('pass')
        elif stdout.find(util_constants.TIMEOUT_TOKEN) >= 0:
            state.add_result(name, 'timeout')
            state.log_.writeln('timeout')
        else:
            state.add_result(name, 'failure')
            state.log_.writeln('failure')
            state.log_.writeln(stdout)
    else:
        if stderr:
            state.log_.log(stderr)
        state.add_result(name, 'error')
        state.log_.writeln('error')
    return True

def check_lldbserver_exists(state):
    '''This function will check that lldb-server exists on the
    target device and that it is executable

    Raises:
        TestSuiteError: If lldb-server does not exist on the target
    '''
    assert state

    message = "Unable to verify valid lldb-server on target"

    android = state.get_android()
    assert android

    cmd = state.lldb_server_path_
    out = android.shell(cmd, False)
    if not type(out) is str:
        raise TestSuiteException(message)
    if out.find('Usage:') < 0:
        raise TestSuiteException(message)

def suite_pre_run(state):
    '''This function is executed before the test cases are run (setup)

    Args:
        state: Test suite state collection, instance of State

    Return:
        True if the pre_run step completes without error.
        Checks made:
            Validating that adb exists and runs
            Validating that a device is attached
            We have root access to the device
            All test binaries were pushed to the device
            The port for lldb-server was forwarded correctly

    Raises:
        AssertionError: When assertions fail
    '''
    assert state
    try:
        android = state.get_android()
        bundle = state.get_bundle()
        log = state.get_log()
        assert android
        assert bundle
        assert log

        # validate ADB helper class
        android.validate_adb()
        log.writeln('Located ADB')
        android.validate_device()
        log.writeln('Located device ' + android.device_)
        # elevate to root user
        android.adb_root()
        android.wait_for_device()
        # check that lldb-server exists on device
        android.clean_device()
        check_lldbserver_exists(state)

        if not state.noinstall_:
            # push all tests to the device
            bundle.push_all(state.installabi_)
            log.writeln('Pushed all tests')
        # forward port for lldb-server
        android.forward_port(state.host_port_,
                             state.device_port_)
        log.writeln('Pre run complete')

    except TestSuiteException as expt:
        print str(expt)
        return False
    return True

def suite_post_run(state):
    '''This function is executed after the test cases have run (teardown)

    Args:
        state: Test suite state collection, instance of State
    '''
    total = 0
    passes = 0

    results = ET.Element('testsuite')
    results.attrib['name'] = 'LLDB RS Test Suite'

    for key, value in state.results_.iteritems():
        total += 1
        if value == 'pass':
            passes += 1

        #Testcase name, followed by pass, failure or error elements
        testcase = ET.Element('testcase')
        testcase.attrib['name'] = key
        result_element=ET.Element(value)
        result_element.text=key
        testcase.append(result_element)
        results.append(testcase)

    print '{0} of {1} passed'.format(passes, total)
    if total:
        print '{0}% rate'.format((passes*100)/total)

    results.attrib['tests'] = str(total)
    state.results_file_.log(ET.tostring(results, encoding='iso-8859-1'))

def discover_tests(state):
    '''Discover all tests in the tests directory

    Returns:
        List of strings, test file names from the tests/ dir
    '''
    tests = []

    single_test = state.get_single_test()
    if single_test is None:
        tests_dir = os.path.dirname(os.path.realpath(__file__)) + '/tests'
        for item in os.listdir(tests_dir):
            if item.startswith('test') and item.endswith('.py'):
                tests.append(item)
    else:
        if single_test.endswith('.py'):
            tests.append(single_test)
        else:
            tests.append(single_test + '.py')
    return tests

def deduce_python_path(state):
    '''Try to deduce PYTHONPATH via the LLDB binary

    Args:
        state: Test suite state collection, instance of State

    Returns:
        True if PYTHONPATH has been updated, False otherwise

    Raises:
        TestSuiteException: If lldb path provided in the config or command line
            is incorrect
        AssertionError: If an assertion fails
    '''
    lldb_path = state.lldb_path_
    if not lldb_path:
        # lldb may not be provided in preference of a manual $PYTHONPATH
        return False

    params = [lldb_path, '-P']

    try:
        proc = subprocess.Popen(params, stdout=subprocess.PIPE)
    except OSError as err:
        error_string = 'Could not run lldb at %s: %s' % (lldb_path, str(err))
        raise TestSuiteException(error_string)

    stdout = proc.communicate()[0]
    if stdout:
        stdout = stdout.replace('\n', '')
        os.environ['PYTHONPATH'] = stdout
        return True
    return False

def main():
    '''Test suite entry point'''

    try:
        # parse the command line
        state = State()
        assert state

        # if we can, set PYTHONPATH for lldb bindings
        if not deduce_python_path(state):
            print 'Unable to deduce PYTHONPATH'

        # pre run step
        if not suite_pre_run(state):
            raise TestSuiteException('Test suite pre-run step failed')
        # discover all tests and execute them
        tests = discover_tests(state)
        print 'Found {0} tests'.format(len(tests))
        for item in tests:
            if not run_test(state, item):
                raise TestSuiteException('Error while trying to execute test')
        # post run step
        suite_post_run(state)

        # success
        quit(0)

    except AssertionError:
        print 'Internal test suite error'
        quit(1)

    except TestSuiteException as error:
        print '{0}'.format(str(error))
        quit(2)

def signal_handler(_, _unused):
    ''' Signal handler for a SIGINT interrupt,
    caused by the user typing Ctrl-C'''
    # pylint: disable=unused-argument
    # pylint: disable=protected-access
    print 'Ctrl+C!'
    os._exit(1)

# execution trampoline
if __name__ == '__main__':
    signal.signal(signal.SIGINT, signal_handler)
    main()
