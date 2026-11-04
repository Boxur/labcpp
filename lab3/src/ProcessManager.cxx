#include "ProcessManager.hxx"
#include <cassert>
#include <iostream>
#include <new>

namespace ProcessManager {
// holds the procesess
static Entry **data = nullptr;

// holds the next pointer to give out
static Entry **current = nullptr;

// holds current capacity
static std::size_t capacity = 0;

// counts all active procesesss
static std::size_t process_counter = 0;

// counts all bytes used by procesess
static std::size_t total_mapped_byte_count = 0;
} // namespace ProcessManager

std::size_t get_real_size() {
  return static_cast<std::size_t>(ProcessManager::current -
                                  ProcessManager::data);
}

void ProcessManager::print_report() {
  if (!ProcessManager::data) {
    std::cout << "ProcessManager is not initialized" << std::endl;
    return;
  }

  std::cout << "Process report:" << std::endl;
  for (std::size_t i{}; i < get_real_size(); ++i) {
    if (ProcessManager::data[i] == nullptr)
      continue;
    std::cout << "PID: " << ProcessManager::data[i]->pid
              << ", memory: " << ProcessManager::data[i]->mapped_byte_count
              << std::endl;
  }
}

void ProcessManager::initialize(std::size_t initial_capacity) {
  assert(initial_capacity > 0);
  ProcessManager::data =
      new (std::nothrow) ProcessManager::Entry *[initial_capacity]();
  ProcessManager::current = ProcessManager::data;
  ProcessManager::capacity = initial_capacity;
}

bool ProcessManager::register_process(std::size_t PID, std::size_t size) {
  for (std::size_t i{}; i < get_real_size(); ++i) {
    if (ProcessManager::data[i] == nullptr)
      continue;
    if (ProcessManager::data[i]->pid == PID)
      return false;
  }
  ProcessManager::Entry *new_entry =
      new (std::nothrow) ProcessManager::Entry{PID, size};
  if (new_entry == nullptr)
    return false;
  if (get_real_size() == ProcessManager::capacity) {
    std::size_t new_capacity =
        ProcessManager::capacity + (ProcessManager::capacity + 1) / 2;
    ProcessManager::Entry **new_data =
        new (std::nothrow) ProcessManager::Entry *[new_capacity]();
    if (new_data == nullptr) {
      delete new_entry;
      return false;
    }
    for (std::size_t i{}; i < get_real_size(); ++i) {
      new_data[i] = ProcessManager::data[i];
    }
    ProcessManager::current =
        new_data + (ProcessManager::current - ProcessManager::data);

    delete[] ProcessManager::data;
    ProcessManager::data = new_data;
    ProcessManager::capacity = new_capacity;
  }
  bool found = false;
  for (std::size_t i{}; i < get_real_size(); ++i) {
    if (ProcessManager::data[i] == nullptr) {
      found = true;
      ProcessManager::data[i] = new_entry;
    }
  }
  if (!found) {
    *ProcessManager::current = new_entry;
    ++ProcessManager::current;
  }
  ++ProcessManager::process_counter;
  ProcessManager::total_mapped_byte_count += size;
  return true;
}

ProcessManager::Entry *ProcessManager::get_entry(std::size_t PID) {
  for (std::size_t i{}; i < get_real_size(); ++i) {
    if (ProcessManager::data[i] == nullptr)
      continue;
    if (ProcessManager::data[i]->pid == PID)
      return ProcessManager::data[i];
  }
  return nullptr;
}

void ProcessManager::unregister_process(std::size_t PID) {
  for (std::size_t i{}; i < ProcessManager::process_count(); ++i) {
    if (ProcessManager::data[i] == nullptr)
      continue;
    if (ProcessManager::data[i]->pid == PID) {
      --ProcessManager::process_counter;
      ProcessManager::total_mapped_byte_count -=
          ProcessManager::data[i]->mapped_byte_count;
      delete ProcessManager::data[i];
      ProcessManager::data[i] = nullptr;
      return;
    }
  }
}

std::size_t ProcessManager::total_memory_usage() {
  return ProcessManager::total_mapped_byte_count;
}

std::size_t ProcessManager::process_count() {
  return ProcessManager::process_counter;
}

void ProcessManager::shutdown() {
  if (ProcessManager::data == nullptr)
    return;
  for (std::size_t i{}; i < get_real_size(); ++i) {
    if (ProcessManager::data[i] == nullptr)
      continue;
    delete ProcessManager::data[i];
  }
  delete[] ProcessManager::data;
  ProcessManager::data = nullptr;
  ProcessManager::capacity = 0;
  ProcessManager::process_counter = 0;
  ProcessManager::total_mapped_byte_count = 0;
}
