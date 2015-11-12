'''Module that contains TestBase, the base class of all tests.'''

import re

class TestBase(object):
    '''Base class for all tests. Provides some common functionality.'''

    log_ = [] # output log
    lldb_ = None # handle to the lldb module
    ci_ = None # instance of the lldb command interpreter for this test

    def __init__(self, device_port, device):
        pass

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            String that is the name of the binary that this test should be run
            with.
        '''
        raise NotImplementedError

    def run(self, dbg, remote_pid, lldb):
        '''execute the actual test

        Args:
            dbg: The instance of the SBDebugger that is used to test commands.
            remote_pid: The integer that is the process id of the binary that
                the debugger is attached to.
            lldb: A handle to the lldb module.

        Returns:
            True if the test passed, or False if not.
        '''
        raise NotImplementedError

    def post_run(self):
        '''clean up after'''
        pass

    def get_log(self):
        '''get the lldb log

        Returns:
            A string which is the contents of the log.
        '''
        if self.log_ is None:
            return []
        return self.log_

    def log_append(self, cmd):
        '''Append a string to the log.

        Args:
            cmd: The string to append to the log.
        '''
        if self.log_ is None:
            self.log_ = []
        self.log_.append(cmd)

    def find_in_output(self, lldb, cmd_interp, cmd, strings_to_find,
                       regex_strings_to_find=None):
        '''Runs an lldb command and
           checks the output for a series of strings.

        Args:
            lldb: A handle to the lldb module.
            cmd_interp: The instance of the SBCommandInterpreter that runs the
                command.
            cmd: The string that is the lldb command to run.
            strings_to_find: A list of strings that should be present in lldb's
                output.
            regex_strings_to_find: A list of regular expressions that should
                match lldb's output.

        Returns:
            True if all expected strings were found in the command interpreter's
            output, False otherwise.
        '''
        res = lldb.SBCommandReturnObject()

        self.log_append(cmd)

        cmd_interp.HandleCommand(cmd, res)
        if not res.Succeeded():
            print 'Command {0} failed.'.format(cmd)
            print ' The output was: {0}'.format(res.GetError())
            return False

        output = res.GetOutput()
        self.log_append(output)

        for string in strings_to_find:
            if not string in output:
                print 'Expected to find "{0}" in the output.'.format(string)
                if output:
                    print ' Found: {0}'.format(output)
                else:
                    print ' Command {0} had no output.'.format(cmd)
                return False

        if regex_strings_to_find:
            for regex in regex_strings_to_find:
                match = re.search(regex, output)
                if not match:
                    print 'Expected to find regular expression "{0}"' \
                          ' in the output.'.format(regex)
                    if output:
                        print ' Found: {0}'.format(output)
                    else:
                        print ' Command {0} had no output.'.format(cmd)
                    return False
                else:
                    msg = 'Found match to regex {0}: {1}'.format(regex,
                                                                 match.group())
                    self.log_append(msg)

        return True

    class TestFail(Exception):
        '''An exception that is thrown when a line in a test fails,
           i.e. a lldb command does not return the expected string.'''
        pass

    def test_assert(self, cond):
        '''Check a given condition and raise the TestFail exception
           if it is False.

        Args:
            cond: The boolean condition to check.

        Raises:
            TestFail: The condition was false.
        '''
        if not cond:
            raise self.TestFail()

    def try_command(self, cmd, expected, expected_regex=None):
        '''run an lldb command and match the expected response

        Args:
            cmd: The string representing the lldb command to run.
            expected: A list of strings that should be present in lldb's
                output.
            expected_regex: A list of regular expressions that should
                match lldb's output.

        Raises:
            TestFail: One of the expected strings were not found in the lldb
            output.
        '''
        assert self.lldb_
        assert self.ci_
        self.test_assert(self.find_in_output(self.lldb_,
                                             self.ci_,
                                             cmd,
                                             expected,
                                             expected_regex))
