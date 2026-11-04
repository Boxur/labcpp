#ifndef SCHEDULER_H_
#define SCHEDULER_H_
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#define INTERFACE extern "C"
namespace Scheduler {
#else
#define INTERFACE
#endif

// specifies the time strategy to use
typedef enum { SCHED_STRAT_FIFO, SCHED_STRAT_RR } time_strat;

// flags for the scheduler
typedef enum {
  SCHED_FLAG_VERBOSE = 1,
  SCHED_FLAG_STOP_ON_COMPLETION = 1 << 1
} flags;

// priority to use for the SchedulerTask
typedef enum { PRIORITY_HIGH, PRIORITY_NORMAL, PRIORITY_LOW } priority;

// SchedulerTask status
typedef enum { TASK_READY, TASK_RUNNING, TASK_FINISHED } readiness;

// status returned when adding tasks to the scheduler
typedef enum { SCHED_STATUS_OK, SCHED_STATUS_ERROR } status;

// config to create the scheduler
typedef struct {
  time_strat tstrat;
  size_t min_time;
  uint32_t fl;
} SchedulerConfig;

// a task that can be added to the scheduler
typedef struct {
  size_t id;
  priority p;
  readiness status;
  size_t ticks;
} SchedulerTask;

// Scheduler itself
// interfejs:
// ...
// ...
// ble ble ble serio nie chce pisac useless dokumentacji
typedef struct {
  SchedulerTask tasks[32];
  size_t step;
  size_t current;
  size_t last;
  size_t running;
  time_strat ts;
  uint32_t flags;
} Scheduler;

// creates scheduler with given config
INTERFACE Scheduler scheduler_create(SchedulerConfig *sconfig);

// adds multiple tasks to the scheduler
INTERFACE status scheduler_add_tasks(Scheduler *scheduler, SchedulerTask *tasks,
                                     size_t size);

// adds a sinlge task to the scheduler
INTERFACE status scheduler_add_task(Scheduler *scheduler, SchedulerTask task);

// runs the scheduler for a customizable amount of cycles
INTERFACE void scheduler_run(Scheduler *scheduler, size_t duration);

// runs the scheduler for a single cycle
INTERFACE void scheduler_run_one(Scheduler *scheduler);

#ifdef __cplusplus
// runs the scheduler for a customizable amount of cycles
void run(Scheduler *scheduer, size_t duration = 1);

// adds multiple tasks to the scheduler
status add(Scheduler *scheduler, SchedulerTask *tasks, size_t size);

// adds a single task to the scheduler
status add(Scheduler *scheduler, SchedulerTask tasks);

// creates a scheduler based on the config
Scheduler create(SchedulerConfig *config);
} // namespace Scheduler
#endif

#endif
