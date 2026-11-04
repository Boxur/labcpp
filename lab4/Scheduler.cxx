#include "Scheduler.h"
#include "stdio.h"

#ifdef __cplusplus
namespace Scheduler {
#endif

INTERFACE Scheduler scheduler_create(SchedulerConfig *config) {
  Scheduler r = {{}, config->min_time, 0, 0, 0, config->tstrat, config->fl};
  return r;
}

INTERFACE status scheduler_add_tasks(Scheduler *scheduler, SchedulerTask *tasks,
                                     size_t size) {

  if (size == 0 || (scheduler->last - scheduler->current + 32) % 32 + size > 32)
    return SCHED_STATUS_ERROR;
  for (size_t i = 0; i < size; ++i) {
    scheduler->tasks[scheduler->last] = tasks[i];
    scheduler->last++;
    scheduler->last %= 32;
  }
  return SCHED_STATUS_OK;
}

INTERFACE status scheduler_add_task(Scheduler *scheduler, SchedulerTask task) {
  if ((scheduler->last + 1) % 32 == scheduler->current)
    return SCHED_STATUS_ERROR;
  scheduler->tasks[scheduler->last++] = task;
  return SCHED_STATUS_OK;
}

INTERFACE void scheduler_run(Scheduler *scheduler, size_t ticks) {
  for (size_t i = 0; i < ticks; ++i)
    scheduler_run_one(scheduler);
}

INTERFACE void scheduler_run_one(Scheduler *scheduler) {

  while (scheduler->tasks[scheduler->running].status == TASK_FINISHED) {
    ++scheduler->running;
    if (scheduler->running == scheduler->last)
      scheduler->running = scheduler->current;
  }

  SchedulerTask *task;

  task = &scheduler->tasks[scheduler->running];
  if (scheduler->ts == SCHED_STRAT_FIFO)
    task->status = TASK_RUNNING;
  else {
    scheduler->running++;
    if (scheduler->running == scheduler->last)
      scheduler->running = scheduler->current;
  }

  if (task->ticks <= scheduler->step) {
    task->ticks = 0;
    if ((scheduler->flags & SCHED_FLAG_STOP_ON_COMPLETION) != 0)
      task->status = TASK_FINISHED;

  } else
    task->ticks -= scheduler->step;
  // tak wiem powinna byc osobna fdunkcja ale malo czasu
  if ((scheduler->flags & SCHED_FLAG_VERBOSE) != 0) {
    printf("--- Scheduler status ---\n");
    for (size_t i = scheduler->current; i != scheduler->last;
         i = (i + 1) % 32) {
      SchedulerTask *task = &(scheduler->tasks[i]);
      printf("Task %lu: ", task->id);
      if (task->status == TASK_READY)
        printf("READY");
      else if (task->status == TASK_FINISHED)
        printf("FINISHED");
      else
        printf("RUNNING");
      printf(", remaining ticks: %lu\n", task->ticks);
    }
    printf("------------------------\n\n");
  }
}

#ifdef __cplusplus
void run(Scheduler *scheduler, size_t duration) {
  scheduler_run(scheduler, duration);
}

void run(Scheduler *scheduler) { scheduler_run_one(scheduler); }

status add(Scheduler *scheduler, SchedulerTask *tasks, size_t size) {
  return scheduler_add_tasks(scheduler, tasks, size);
}

status add(Scheduler *scheduler, SchedulerTask task) {
  return scheduler_add_task(scheduler, task);
}
Scheduler create(SchedulerConfig *config) { return scheduler_create(config); }
}
#endif
