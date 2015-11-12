'''Module that contains the test TestCoordinates'''

from harness.test_base_remote import TestBaseRemote

class TestCoordinates(TestBaseRemote):
    '''Tests the inpsecting of the range and dimension of coordinates as well
    as the current coordinates.'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            A string containing the name of the binary that this test
            can be run with.
        '''
        return 'JavaDebugWaitAttach'

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        self.try_command('language renderscript status',
                         ['Runtime Library discovered',
                          'Runtime Driver discovered'])

        self.try_command('language renderscript kernel breakpoint set simple_kernel',
                         ['Breakpoint(s) created',
                          '(pending)'])

        # Check the initial conditions.
        self.lldb_continue()
        self.inspect_coordinates((0, 0, 0));

        # Check two more steps.
        self.lldb_continue()
        self.inspect_coordinates((1, 0, 0));
        self.lldb_continue()
        self.inspect_coordinates((2, 0, 0));

        # After 500 more steps we should have advanced one step in the y dimension.
        for x in range(0, 500):
            self.lldb_continue()
        self.inspect_coordinates((2, 1, 0));


    def lldb_continue(self):
        '''Try 'continue' lldb command. Expect to hit a breakpoint.'''
        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

    def inspect_coordinates(self, (x, y, z)):
        '''Run lldb commands to inspect kernel size and coordinates
        and match against expected values.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        self.try_command('frame select --relative 1',
                         ['librs.simple.so`simple_kernel.expand',
                         'at generated.rs:1'])

        # Inspect the invocation length, should be the same every time.
        self.try_command('expr p->dim',
                         ['x = 500',
                          'y = 500',
                          'z = 0'])

        # The X coordinate is in the rsIndex variable.
        self.try_command('expr rsIndex',
                          ['= ' + str(x)]);

        # Inspect the Y and Z coordinates.
        self.try_command('expr p->current',
                         ['x = ' + str(0),
                          'y = ' + str(y),
                          'z = ' + str(z)])


