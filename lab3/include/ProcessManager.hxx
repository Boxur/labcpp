#ifndef PROCESS_MANAGER_HXX_
#define PROCESS_MANAGER_HXX_

#include <cstddef>

namespace ProcessManager {
// holds info about a process
struct Entry {
  std::size_t pid;
  std::size_t mapped_byte_count;
};

// prints a report about all procesess
extern void print_report();

// initializes the container
extern void initialize(std::size_t initial_capacity);

// registers a new process to the manager
extern bool register_process(std::size_t PID, std::size_t size);

// retrieves an entry from the manager
// returns nullptr if not found
// pointer can be ivalidated if the process is unregistered or the manager has
// been shutdown
extern Entry *get_entry(std::size_t PID);

// unregisters a process from the manager
extern void unregister_process(std::size_t PID);

// returns the total memory usage of the procesess
extern std::size_t total_memory_usage();

// returns the count of registered procesess
extern std::size_t process_count();

// shuts down the manager, dealocates all procesess
extern void shutdown();

} // namespace ProcessManager

#endif
