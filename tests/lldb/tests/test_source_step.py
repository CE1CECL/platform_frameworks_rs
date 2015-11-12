'''Module that contains the test TestSourceStep'''

from harness.test_base_remote import TestBaseRemote

class TestSourceStep(TestBaseRemote):
    '''Test stepping through the source using step-in, -over and -out.'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            String that is the name of the binary that this test should be run
            with.
        '''
        return "BranchingFunCalls"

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

        self.try_command('b -f scalars.rs -l 47',
                         ['(pending)'])

        self.try_command('process continue',
                         ['stopped',
                          'stop reason = breakpoint',
                          'scalars.rs:47',
                          '-> 47',
                          'int i = in;'])
        #47     int i = in;
        self.try_command('thread step-in',
                         ['-> 48'])
        #48     float f = (float) i;
        self.try_command('thread step-in',
                         ['-> 49'])
        #49     modify_f(&f);
        self.try_command('thread step-over',
                         ['-> 50'])
        #50  	modify_i(&i);
        self.try_command('thread step-in',
                         ['-> 33'])
        #33         int j = *i;
        self.try_command('b -f scalars.rs -l 38',
                         ['librs.scalars.so`modify_i',
                          'scalars.rs:38'])
        self.try_command('c',
                         ['stop reason = breakpoint',
                          'scalars.rs:38',
                          '-> 38'])
        #38    set_i(i, 0);
        # For the line number anything between #20 and #22 is fine
        self.try_command('thread step-in',
                         [],
                         [r'-> 2[012]'])
        #22    int tmp = b;
        self.try_command('thread step-out',
                         ['-> 38'])
        return
