'''Module that contains the test TestBreakpointKernel2'''

from harness.test_base_remote import TestBaseRemote

class TestBreakpointKernel2(TestBaseRemote):
    '''Tests the setting of a breakpoint on a RS kernel.'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            String that is the name of the binary that this test should be run
            with.
        '''
        return 'JavaInfiniteLoop'

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        self.try_command('language',
                         [])

        self.try_command('language renderscript kernel breakpoint set simple_kernel',
                         ['Breakpoint(s) created',])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        self.try_command('bt',
                         ['stop reason = breakpoint',
                          'frame #0:',
                          'librs.infiniteloop.so',
                          'simple_kernel'],
                         [r'infiniteLoop\.rs:2[78]'])

        self.try_command('breakpoint list',
                         ['resolved = 1'])

        self.try_command('process status',
                         ['stopped',
                          '.so`simple_kernel',
                          'stop reason = breakpoint'])
