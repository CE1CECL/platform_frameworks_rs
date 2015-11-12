'''Module that contains the base class TestBaseRemote'''

from test_base import TestBase

class TestBaseRemote(TestBase):
    '''Base class for all tests that connect to a remote device.
    Provides common functionality to set up the connection and tear it down.'''

    device_ = None # id of the device that adb will communicate with
    device_port_ = None # port used by lldb-server on the device
    platform_ = None # platform

    def __init__(self, device_port, device):
        TestBase.__init__(self, device_port, device)
        self.device_port_ = device_port
        self.platform_ = None
        self.device_ = device

    def post_run(self):
        '''clean up after execution'''
        if self.platform_:
            self.platform_.DisconnectRemote()

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''
        raise NotImplementedError

    def connect_to_platform(self, lldb_module, dbg, remote_pid):
        '''connect to an lldb platform that has been started elsewhere

        Args:
            lldb_module: A handle to the lldb module.
            dbg: The instance of the SBDebugger that should connect to the
                server.
            remote_pid: The integer that is the process id of the binary that
                the debugger should attach to.

        Returns:
            True if the debugger successfully attached to the server and
            process.
        '''
        if type(remote_pid) is int:
            remote_pid = str(remote_pid)

        err1 = dbg.SetCurrentPlatform('remote-android')
        if err1.Fail():
            self.log_append(err1.GetCString())
            return False

        self.platform_ = dbg.GetSelectedPlatform()
        if not self.platform_:
            return False

        connect_string = \
            'adb://{0}:{1}'.format(self.device_, self.device_port_)
        opts = lldb_module.SBPlatformConnectOptions(connect_string)
        err2 = self.platform_.ConnectRemote(opts)
        if err2.Fail():
            self.log_append(err2.GetCString())
            return False

        target = dbg.CreateTarget(None)
        if not target:
            return False

        dbg.SetSelectedTarget(target)
        listener = lldb_module.SBListener()
        err3 = lldb_module.SBError()
        process = target.AttachToProcessWithID(listener, int(remote_pid), err3)
        if err3.Fail() or not process:
            self.log_append(err3.GetCString())
            return False

        return True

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
        assert dbg
        assert remote_pid
        assert lldb

        self.lldb_ = lldb

        try:
            self.test_assert(self.connect_to_platform(lldb, dbg, remote_pid))
            self.ci_ = dbg.GetCommandInterpreter()
            assert self.ci_

            self.test_assert(self.ci_.IsValid())
            self.test_assert(self.ci_.HasCommands())

            self.test_case()

        except self.TestFail:
            return False

        return True
