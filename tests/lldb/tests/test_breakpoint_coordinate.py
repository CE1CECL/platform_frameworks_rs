'''Module that contains the test TestBreakpointCoordinate'''

from harness.test_base_remote import TestBaseRemote

class TestBreakpointCoordinate(TestBaseRemote):
    '''Tests breaking on a specific kernel invocation using
       the -c option to specify the coordinate'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            A string containing the name of the binary that this test
            can be run with.
        '''
        return 'Allocations'

    def check_coordinates(self, (x, y, z), kernel):
        '''Run lldb commands to check that coordinates match against expected values.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        self.try_command('frame select 1',
                         ['librs.allocs.so`%s.expand' % kernel,
                         'at generated.rs:1'])

        # Test X coordinate is in the rsIndex variable.
        self.try_command('expr rsIndex',
                          ['= ' + str(x)])

        # Test the Y and Z coordinates.
        self.try_command('expr p->current',
                         ['y = ' + str(y),
                          'z = ' + str(z)])

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        # Test conditional coordinate in a two dimensions
        self.try_command('language renderscript kernel breakpoint set swizzle_kernel -c 1,1',
                         ['Conditional kernel breakpoint on coordinate 1, 1, 0',
                          'Breakpoint(s) created'])

        # We will delete this breakpoint before we hit it.
        self.try_command('language renderscript kernel breakpoint set swizzle_kernel -c 199,199',
                        ['Conditional kernel breakpoint on coordinate 199, 199, 0',
                         'Breakpoint(s) created'])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.check_coordinates((1,1,0), 'swizzle_kernel')

        # Check breakpoints that have been hit are disabled
        self.try_command('breakpoint list',
                         ["1: RenderScript kernel breakpoint for 'swizzle_kernel', locations = 1 Options: disabled",
                          "2: RenderScript kernel breakpoint for 'swizzle_kernel', locations = 1, resolved = 1"])

        # Delete breakpoint on 199,199,0
        self.try_command('breakpoint delete 2',
                         ['1 breakpoints deleted'])

        # Test conditional coordinate in a single dimension
        self.try_command('language renderscript kernel breakpoint set square_kernel -c 8',
                        ['Conditional kernel breakpoint on coordinate 8, 0, 0',
                         'Breakpoint(s) created'])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.check_coordinates((8,0,0), 'square_kernel')

        # Test conditional coordinate in three dimensions
        self.try_command('language renderscript kernel breakpoint set add_half_kernel -c 0,0,1',
                        ['Conditional kernel breakpoint on coordinate 0, 0, 1',
                         'Breakpoint(s) created'])

        # Test we can set more than one conditional kernel breakpoint and both will be hit
        self.try_command('language renderscript kernel breakpoint set add_half_kernel -c 0,1,2',
                        ['Conditional kernel breakpoint on coordinate 0, 1, 2',
                         'Breakpoint(s) created'])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.check_coordinates((0,0,1), 'add_half_kernel')

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.check_coordinates((0,1,2), 'add_half_kernel')

        # Delete breakpoint which has already been disabled
        self.try_command('breakpoint delete 1',
                         ['1 breakpoints deleted'])

        # Check our delete breakpoints have been removed
        self.try_command('breakpoint list',
                         ["3: RenderScript kernel breakpoint for 'square_kernel', locations = 1 Options: disabled",
                          "4: RenderScript kernel breakpoint for 'add_half_kernel', locations = 1 Options: disabled",
                          "5: RenderScript kernel breakpoint for 'add_half_kernel', locations = 1 Options: disabled"])
