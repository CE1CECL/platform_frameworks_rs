'''Module that contains the test TestLanguageSubcmds'''

from harness.test_base_remote import TestBaseRemote
import os

class TestLanguageSubcmds(TestBaseRemote):
    '''Tests the 'language renderscript' 'kernel', 'context', 'module'
       and 'status' subcommands.'''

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
        '''Run the lldb commands that are being tested.'''
        self.try_command('language',
                         [])

        self.try_command('language renderscript status',
                         ['Runtime Library discovered',
                          'Runtime Driver discovered',
                          'Runtime functions hooked',
                          'rsdAllocationInit',
                          'rsdAllocationRead2D',
                          'rsdScriptInit',
                          'rsdScriptInvokeForEach',
                          'rsdScriptInvokeForEachMulti',
                          'rsdScriptInvokeFunction',
                          'rsdScriptSetGlobalVar'])

        self.try_command('breakpoint set --file simple.rs --line 12',
                         ['(pending)'])

        self.try_command('process continue',
                         [])

        self.try_command('language renderscript kernel',
                         ['breakpoint',
                          'list'])

        self.try_command('language renderscript kernel breakpoint',
                         ['all',
                          'set'])

        self.try_command('language renderscript kernel list',
                         ['RenderScript Kernels',
                          "Resource 'simple'",
                          'root',
                          'simple_kernel'])

        self.try_command('language renderscript context',
                         ['dump'])

        self.try_command('language renderscript context dump',
                         ['Inferred RenderScript Contexts',
                          '1 script instances'])

        self.try_command('language renderscript allocation',
                         ['list',
                          'load',
                          'save',
                          'dump'])

        self.try_command('language renderscript allocation list',
                         ['RenderScript Allocations:'])

        self.try_command('language renderscript allocation list -r',
                         ['RenderScript Allocations:'])

        self.try_command('language renderscript allocation list --refresh',
                         ['RenderScript Allocations:'])

        self.try_command('language renderscript allocation dump 1',
                         ['Data (X, Y, Z):'])

        output_file = os.tmpnam()
        self.try_command('language renderscript allocation dump 1 -f ' + output_file,
                         ["Results written to '%s'" % output_file])

        if os.path.isfile(output_file):
            os.remove(output_file)

        self.try_command('language renderscript allocation dump 1 --file ' + output_file,
                         ["Results written to '%s'" % output_file])

        self.try_command('language renderscript allocation save 1 ' + output_file,
                         ["Allocation written to file '%s'" % output_file])

        self.try_command('language renderscript allocation load 1 ' + output_file,
                         ["Contents of file '%s' read into allocation 1" % output_file])

        self.try_command('language renderscript module',
                         ['dump',
                          'probe'])

        self.try_command('language renderscript module dump',
                         ['RenderScript Modules:',
                          'librs.simple.so',
                          'Debug info loaded',
                          'Globals: 1',
                          'gColor - float4',
                          'Kernels: 3',
                          'root',
                          'simple_kernel',
                          'other_kernel',
                          'java_package_name: com.android.rs.waitattachdebug',
                          'version:'])
