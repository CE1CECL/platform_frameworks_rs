'''This file contains the default test suite config which will be used in
   the case a developer did not supply a custom one'''

import os

class Config(object):
    '''This Config class is used by the test suite to abstract the specifics
       of a user's local setup. This config can be overridden by specifying a
       custom config on the command line.'''

    @property
    def adb_path(self):
        '''Path to android debug bridge'''
        return 'adb'

    @property
    def host_port(self):
        '''The port to forward to lldb-server on the host'''
        return 1234

    @property
    def device_port(self):
        '''The port to forward to lldb-server on the device'''
        return 1234

    @property
    def lldb_server_path(self):
        '''Path to lldb-server on the device'''
        return '/data/lldb-server-3.7.0'

    @property
    def aosp_product_path(self):
        '''The path to the "out" folder of the AOSP'''
        return os.getenv('ANDROID_PRODUCT_OUT')

    @property
    def log_file_path(self):
        '''The path to the folder where the log file will be placed'''
        return os.path.join(os.getcwd(), 'LLDBTestsuiteLog.txt')

    @property
    def results_file_path(self):
        '''The path to the folder where the junit results.xml file will be placed'''
        return os.path.join(os.getcwd(), 'results.xml')

    @property
    def lldb_path(self):
        '''The path to lldb on the host'''
        return 'lldb'

    @property
    def abi(self):
        '''
        The abi to use for installing the tests onto the device. Set the empty
        string or None for the default abi.
        '''
        return ''
