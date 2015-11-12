'''Module that contains the test TestBreakpointKernel1'''

from harness.test_base_remote import TestBaseRemote

class TestBreakpointKernel1(TestBaseRemote):
    '''Tests the setting of a breakpoint on a RS kernel.'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            String that is the name of the binary that this test should be run
            with.
        '''
        return 'JavaDebugWaitAttach'

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        self.try_command('language',
                         [])

        self.try_command('language renderscript status',
                         ['Runtime Library discovered',
                          'Runtime Driver discovered'])

        self.try_command('language renderscript kernel breakpoint set simple_kernel',
                         ['Breakpoint(s) created',
                          '(pending)'])

        # Try set a breakpoint on a kernel which doesn't exist
        self.try_command('language renderscript kernel breakpoint set imaginary_kernel',
                         ['Breakpoint(s) created',
                          '(pending)'])

        self.try_command('breakpoint list',
                         ["'simple_kernel', locations = 0 (pending)",
                          "'imaginary_kernel', locations = 0 (pending)"])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.try_command('bt',
                         ['stop reason = breakpoint',
                          'frame #0:',
                          'librs.simple.so',
                          'simple_kernel'])

        self.try_command('breakpoint list',
                         ["'imaginary_kernel', locations = 0 (pending)",
                          "'simple_kernel', locations = 1, resolved = 1"])

        # Delete breakpoint on kernel which doesn't exist.
        self.try_command('breakpoint delete 2',
                         ['1 breakpoints deleted'])

        self.try_command('breakpoint list',
                         ["'simple_kernel', locations = 1, resolved = 1"])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.try_command('breakpoint list',
                         ["'simple_kernel', locations = 1, resolved = 1"])

        self.try_command('breakpoint delete 1',
                         ['1 breakpoints deleted'])

        self.try_command('breakpoint list',
                         ['No breakpoints currently set'])
