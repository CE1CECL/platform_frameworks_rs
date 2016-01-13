package com.android.example.cannylive;

import android.util.Log;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.LineNumberReader;
import java.text.DecimalFormat;

public class CpuStats {
    static final String TAG = "CpuStats";
    static final String BASE = "/sys/devices/system/cpu/";
    static final String TIME_IN_STATE = "/cpufreq/stats/time_in_state";
    static final String CPUINFO = "/proc/cpuinfo";
    final static String[] statNames = {
            "pid", "tcomm", "state", "ppid", "pgid", "sid", "tty_nr", "tty_pgrp", "flags",
            "min_flt", "cmin_flt", "maj_flt", "cmaj_flt", "utime", "stime", "cutime", "cstime",
            "priority", "nice", "num_threads", "it_real_value", "start_time", "vsize",
            "rss", "rsslim", "start_code", "end_code", "start_stack", "esp", "eip", "pending",
            "blocked", "sigign", "sigcatch", "wchan", "zero1", "zero2", "exit_signal", "cpu",
            "rt_priority", "policy"};

    public static void measure() {
        logcat(CPUINFO);
        logcat(MYSTATS);
        int cpuCount = 0;
        for (int i = 0; i < 8; i++) {
            File f = new File(BASE + "/cpu" + i + TIME_IN_STATE);
            if (f.exists()) {
                try {
                    FileReader fr = new FileReader(f);
                    LineNumberReader lnr = new LineNumberReader(fr);
                    Log.v(TAG, "cpu[" + i + "] " + lnr.readLine());
                } catch (Exception e) {
                    e.printStackTrace();
                }
                cpuCount++;
            }
        }
        Log.v(TAG, ">> Number of CPUs " + cpuCount);
    }

    long[] mValues;

    public void mark() {
        mValues = getValues();
    }

    long[] getValues() {
        String s = getStat();
        String[] sp = s.split(" ");
        printstat(sp);
        long[] v = new long[sp.length];
        for (int i = 0; i < v.length; i++) {
            try {
                v[i] = Long.parseLong(sp[i]);
            } catch (NumberFormatException e) {
            }
        }
        return v;
    }

    public String log() {
        long[] tmp = getValues();
        String s = "";

        long v = tmp[13] - mValues[13];
        s += v + " ";

        v = tmp[14] - mValues[14];
        s += v + " ";
        v = tmp[15] - mValues[15];
        s += v + " ";
        v = tmp[16] - mValues[16];
        s += v + " ";

        mValues = tmp;
        return s;
    }

    public static String getStat() {
        try {
            FileReader fr = new FileReader(MYSTATS);
            LineNumberReader lnr = new LineNumberReader(fr);
            String s = lnr.readLine();
            lnr.close();
            return s;
        } catch (Exception e) {
            e.printStackTrace();
        }
        return "";
    }

    public static void logcat(String file) {
        try {
            FileReader fr = new FileReader(file);
            LineNumberReader lnr = new LineNumberReader(fr);
            for (String s = lnr.readLine(); s != null; s = lnr.readLine()) {
                Log.v(TAG, s);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    void printone(String s, String v) {
        Log.v(TAG, s + "=" + v);
    }

    void printstr(String s, String v) {
        Log.v(TAG, s + "=" + v);

    }

    void printchar(String s, String v) {
        Log.v(TAG, s + "=" + v);

    }

    void printtime(String s, String v) {
        Log.v(TAG, s + "=t=" + v);

    }

    void printtimediff(String s, String v) {
        Log.v(TAG, s + "=d=" + v);
    }

    void printonex(String s, String v) {
        Log.v(TAG, s + "=x=" + v);

    }

    void printstat(String[] v) {

//        printone(statNames[0], v[0]);
//        printstr(statNames[1], v[1]);
//        printchar(statNames[2], v[2]);
//        printone(statNames[3], v[3]);
//        printone(statNames[4], v[4]);
//        printone(statNames[5], v[5]);
//        printone(statNames[6], v[6]);
        printone(statNames[7], v[7]);
        printone(statNames[8], v[8]);
        printone(statNames[9], v[9]);
        printone(statNames[10], v[10]);
        printone(statNames[11], v[11]);
        printone(statNames[12], v[12]);
        printtime(statNames[13], v[13]);
        printtime(statNames[14], v[14]);
        printtime(statNames[15], v[15]);
        printtime(statNames[16], v[16]);
        printone(statNames[17], v[17]);
        printone(statNames[18], v[18]);
        printone(statNames[19], v[19]);
        printtime(statNames[20], v[20]);
        printtimediff(statNames[21], v[21]);
//        printone(statNames[22], v[22]);
//        printone(statNames[23], v[23]);
//        printone(statNames[24], v[24]);
//        printone(statNames[25], v[25]);
//        printone(statNames[26], v[26]);
//        printone(statNames[27], v[27]);
//        printone(statNames[28], v[28]);
//        printone(statNames[29], v[29]);
//        printonex(statNames[30], v[30]);
//        printonex(statNames[31], v[31]);
//        printonex(statNames[32], v[32]);
//        printonex(statNames[33], v[33]);
//        printone(statNames[34], v[34]);
//        printone(statNames[35], v[35]);
//        printone(statNames[36], v[36]);
//        printonex(statNames[37], v[37]);
//        printone(statNames[38], v[38]);
//        printone(statNames[39], v[39]);
//        printone(statNames[40], v[40]);
    }

    static final String MYSTATS = "/proc/self/stat";
    static long[] ticks = new long[4];
    static long time;

    public static void cpu_mark() {
        try {
            FileReader fr = new FileReader(MYSTATS);
            LineNumberReader lnr = new LineNumberReader(fr);
            for (; ; ) {
                String str = lnr.readLine();
                if (str == null) break;
                String sp[] = str.split(" ");
                ticks[0] = Long.parseLong(sp[13]);
                ticks[1] = Long.parseLong(sp[14]);
                ticks[2] = Long.parseLong(sp[15]);
                ticks[3] = Long.parseLong(sp[16]);
            }
            lnr.close();
            fr.close();
        } catch (Exception e) {
            // TODO(hoford): Auto-generated catch block
            e.printStackTrace();
        }
        time = System.nanoTime();
    }
    static DecimalFormat df = new DecimalFormat("##.##");
    public static String cpu_measure() {
        String ret = "";
        long userDelta = 0;
        try {
            FileReader fr = new FileReader(MYSTATS);
            LineNumberReader lnr = new LineNumberReader(fr);
            for (; ; ) {
                String str = lnr.readLine();
                if (str == null) break;
                String sp[] = str.split(" ");
                long user = Long.parseLong(sp[13]);
                long kernel = Long.parseLong(sp[14]);
                long cuser = Long.parseLong(sp[15]);
                long ckernel = Long.parseLong(sp[16]);

                ret = (user - ticks[0]) + "u," + (kernel - ticks[1])+"k";
                userDelta = user - ticks[0];
                ticks[0] = user;
                ticks[1] = kernel;
                ticks[2] = cuser;
                ticks[3] = ckernel;
            }
            lnr.close();
            fr.close();
            long ntime = System.nanoTime();
            long gpu_to_cpu = (userDelta * 1000) / (long) ((ntime - time) / 1E6);

            ret =  df.format((ntime - time)*1E-6)+"ms (" + gpu_to_cpu + "%)(" + ret + ")";
            time = ntime;
        } catch (Exception e) {

            e.printStackTrace();
        }

        return ret;
    }
}
