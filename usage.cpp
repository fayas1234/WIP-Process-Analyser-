#include <iostream>
#include "usagemonitor.h"
#include <fstream>
#include <string>
#include <sstream>
#include <unistd.h>

using namespace std;

UsageMon::UsageMon(QObject *parent)
    : QObject(parent)
{
}

int UsageMon::monitorCPU(const char *pid)
{
        // Fetch CPU /proc/stat and parse
        ifstream sys("/proc/stat");

        if (!sys.is_open())
        {
            cout << "Could not open /proc/stat" << endl;

            return (EPERMISSION);
        }

        string line;
        getline(sys, line);

        stringstream linestream(line);

        unsigned long long total_cpu = 0;
        while (linestream >> line)
        {
            if (line != "cpu")
            {
                total_cpu += stoull(line);
            }
        }

        cout << "CPU Time: " << total_cpu << endl;

        // Fetch Process /proc/pid/stat and parse

        ifstream proc(string("/proc/") + pid + "/stat");

        if (!proc.is_open())
        {
            cout << "Could not open " << string("/proc/") + pid + "/stat" << endl;

            return (EPERMISSION);
        }

        getline(proc, line);

        linestream.clear();
        linestream.str(line);

        string procUsageEntries[PROC_USAGE_LEN];

        int index = 0;
        while (linestream >> line)
        {
            procUsageEntries[index++] = line;
        }

        // Sum of user CPU time and System CPU time
        unsigned long long proc_time = stoull(procUsageEntries[UTIME]) + stoull(procUsageEntries[STIME]);

        cout << "Process State: " << procUsageEntries[STATE] << endl;

        cout << "Process Time: " << proc_time << endl;

        cout << "CPU utilisation: " << (static_cast<double>(proc_time) / total_cpu) * 100.0 << endl;


        double cpuUsage=(static_cast<double>(proc_time) / total_cpu) * 100.0 ;

    emit cpuPointReady(cpuUsage);

    return (EOK);
}

int UsageMon::monitorThread(const char *pid)
{
    int count = 1;
    while (count != 5)
    {
        // Fetch Process /proc/pid/stat and parse

        string line;

        ifstream proc(string("/proc/") + pid + "/stat");

        if (!proc.is_open())
        {
            cout << "Could not open " << string("/proc/") + pid + "/stat" << endl;

            return (EPERMISSION);
        }

        getline(proc, line);

        stringstream linestream(line);

        string procUsageEntries[PROC_USAGE_LEN];

        int index = 0;
        while (linestream >> line)
        {
            procUsageEntries[index++] = line;
        }

        // Print number of threads used by the process

        cout << "Threads: " << procUsageEntries[NUM_THREADS] << endl;

        sleep(1);

        count++;
    }

    return (EOK);
}

int UsageMon::monitorMemoryRSS(const char *pid)
{
    int count = 1;
    while (count != 5)
    {
        // Fetch Process /proc/pid/stat and parse

        string line;

        ifstream proc(string("/proc/") + pid + "/stat");

        if (!proc.is_open())
        {
            cout << "Could not open " << string("/proc/") + pid + "/stat" << endl;

            return (EPERMISSION);
        }

        getline(proc, line);

        stringstream linestream(line);

        string procUsageEntries[PROC_USAGE_LEN];

        int index = 0;
        while (linestream >> line)
        {
            procUsageEntries[index++] = line;
        }

        // Print number of threads used by the process
        cout << "Page size in bytes: " << getpagesize() << endl;
        cout << "RAM occupied by process in MB: " << (stoull(procUsageEntries[RSS]) * getpagesize()) / (1024.0 * 1024.0) << endl;
        cout << "Virtual memmory occupied by process in MB: " << stoull(procUsageEntries[VSIZE]) / (1024.0 * 1024.0) << endl;

        sleep(1);

        count++;
    }

    return (EOK);
}
