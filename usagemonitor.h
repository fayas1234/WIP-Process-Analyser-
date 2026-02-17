#ifndef USAGEMONITOR_H
#define USAGEMONITOR_H

#endif // USAGEMONITOR_H

#include <QObject>

// TODO: Define more if possible
enum errorCodes
{
    EOK = 0,
    EPERMISSION,
    EUNEX
};

typedef enum errorCodes ReturnVals;

enum ProcStatField
{
    PID = 0,     // pid
    COMM,        // filename of executable, in parentheses
    STATE,       // process state
    PPID,        // parent pid
    PGRP,        // process group
    SESSION,     // session ID
    TTY_NR,      // controlling terminal
    TPGID,       // foreground process group ID
    FLAGS,       // kernel flags
    MINFLT,      // minor faults
    CMINFLT,     // child minor faults
    MAJFLT,      // major faults
    CMAJFLT,     // child major faults
    UTIME,       // user CPU time
    STIME,       // system CPU time
    CUTIME,      // children's user time
    CSTIME,      // children's system time
    PRIORITY,    // priority
    NICE,        // nice value
    NUM_THREADS, // number of threads
    ITREALVALUE, // obsolete
    STARTTIME,   // process start time
    VSIZE,       // virtual memory size (bytes)
    RSS,         // resident set size (pages)
    RSSLIM,      // RSS limit
    STARTCODE,
    ENDCODE,
    STARTSTACK,
    KSTKESP,
    KSTKEIP,
    PSIGNAL,
    BLOCKED,
    SIGIGNORE,
    SIGCATCH,
    WCHAN,
    NSWP,
    CREDITS,
    ZERO,
    CPU,
    RT_PRIORITY,
    POLICY,
    DELAYACCT_BLKS,
    GUEST_TIME,
    CGUEST_TIME,
    START_DATA,
    END_DATA,
    START_BRK,
    ARG_START,
    ARG_END,
    ENV_START,
    ENV_END,
    EXIT_CODE
};

typedef enum ProcStatField ProcEntry;

#define PROC_USAGE_LEN 52

class UsageMon : public QObject
{
    Q_OBJECT

public:
    explicit UsageMon(QObject *parent = nullptr);
    int monitorCPU(const char *pid);
    int monitorThread(const char *pid);
    int monitorMemoryRSS(const char *pid);

signals:
    void cpuPointReady(double value);
};


