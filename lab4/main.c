
#include <assert.h>
#include <stdio.h>

#include "Scheduler.h"

int main() {

#ifdef __cplusplus
  std::cout << "Jesteśmy w C++!\n\n";
#else
  printf("Jesteśmy w C!\n\n");
#endif

  printf("FIFO\n");

  SchedulerConfig config_fifo = {
      SCHED_STRAT_FIFO, 2, SCHED_FLAG_VERBOSE | SCHED_FLAG_STOP_ON_COMPLETION};

  Scheduler scheduler_fifo = scheduler_create(&config_fifo);

  SchedulerTask tasks[] = {{10, PRIORITY_HIGH, TASK_READY, 4},
                           {11, PRIORITY_NORMAL, TASK_READY, 5},
                           {12, PRIORITY_LOW, TASK_READY, 1}};

  SchedulerTask single_task = {13, PRIORITY_HIGH, TASK_READY, 400};

  if (SCHED_STATUS_OK != scheduler_add_tasks(&scheduler_fifo, tasks, 3)) {

    assert(false && "Adding tasks failed.");
    return -1;
  }

  if (SCHED_STATUS_OK != scheduler_add_task(&scheduler_fifo, single_task)) {

    assert(false && "Adding task failed.");
    return -1;
  }

  scheduler_run(&scheduler_fifo, 6);
  scheduler_run_one(&scheduler_fifo);

  printf("\n\n\nRR\n");

  SchedulerConfig config_rr = {
      SCHED_STRAT_RR, 2, SCHED_FLAG_VERBOSE | SCHED_FLAG_STOP_ON_COMPLETION};

  Scheduler scheduler_rr = scheduler_create(&config_rr);

  if (SCHED_STATUS_OK != scheduler_add_tasks(&scheduler_rr, tasks, 3)) {

    assert(false && "Adding tasks failed.");
    return -1;
  }

  if (SCHED_STATUS_OK != scheduler_add_task(&scheduler_rr, single_task)) {

    assert(false && "Adding task failed.");
    return -1;
  }

  scheduler_run(&scheduler_rr, 6);
  scheduler_run_one(&scheduler_rr);

  return 0;
}
