#include <stdio.h>
#include <stdint.h>
#include "task.h"
#include "scheduler.h"
#include "scheduling-algorithms.h"

#define NUM_TASKS  3
#define SIM_END    200

void SimulateTaskScheduling();

int main(int argc, char *argv[])
{
    
}

void SimulateTaskScheduling()
{
    TaskConfig taskCfgs[NUM_TASKS] = {
        // id, name,   period, relDeadline, wCet, ddlTol, isNetwork, isHard
        { 0, "T1",     20,     20,          5,   0,      0,         1 },  // fast periodic
        { 1, "T2",     50,     50,         10,   0,      0,         1 },  // slower periodic
        { 2, "NET",   100,    100,         20,  10,      1,         0 }   // network / soft
    };

    TaskState taskStates[NUM_TASKS];

    Tick now = 0;
    InitializeTasksStates(taskCfgs, taskStates, NUM_TASKS, now);

    SchedulingAlgoType algo = SCHED_ALGO_EDF;
    printf("Starting simulation, algo = %d\n", (int)algo);

    for (now = 0; now < SIM_END; ++now)
    {
        ReleaseTasks(taskStates, NUM_TASKS, now);

        int idx = SelectJobs(taskStates, NUM_TASKS, now, algo);
        if (idx >= 0)
        {
            TaskState *ts = &taskStates[idx];
            TaskConfig *cfg = ts->taskCfg;

            if (ts->remaining == cfg->wCet)
            {
                OnJobStart(ts, now);
            }

            OnJobExecute(ts, now, 1);

            printf("[t=%3u] Run %-4s (rem=%2u, ddl=%3u)\n",
                   (unsigned)now,
                   cfg->name,
                   (unsigned)ts->remaining,
                   (unsigned)ts->abs_deadline);
        }
        else
        {
            printf("[t=%3u] IDLE\n", (unsigned)now);
        }
    }

    printf("\n=== Summary ===\n");
    for (int i = 0; i < NUM_TASKS; ++i)
    {
        TaskState *ts = &taskStates[i];

        double avgResp = 0.0;
        if (ts->jobs_completed > 0)
        {
            avgResp = ts->sum_response_time / (double)ts->jobs_completed;
        }

        printf("Task %-4s: released=%3u, completed=%3u, missed=%3u, avgResp=%.2f\n",
               ts->taskCfg->name,
               (unsigned)ts->jobs_released,
               (unsigned)ts->jobs_completed,
               (unsigned)ts->jobs_missed,
               avgResp);
    }
}