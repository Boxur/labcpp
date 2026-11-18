#include "MessageBuffer.hxx"
#include <cassert>
#include <cstring>
#include <iostream>

namespace MessageBuffer {
bool init(Buffer *buffer, std::size_t capacity) {
  assert(buffer && "buffer not valid");
  assert(capacity != 0);
  for (std::size_t shift = 1; shift < sizeof(std::size_t); shift <<= 1) {
    capacity |= capacity >> shift;
  }
  capacity++;
  char *tempc = new char[capacity]{};
  buffer->head = buffer->tail = 0;
  buffer->messages = tempc;
  buffer->capacity = capacity;
  buffer->mask = buffer->capacity - 1;

  return true;
}

void create_push_str(char *buf, std::size_t len, const char *msg) {
  *reinterpret_cast<std::size_t *>(buf) = len;
  std::strncpy(buf + sizeof(std::size_t), msg, len);
}

void go_next(Buffer *buffer) {
  std::size_t buf;
  if (!peek_size(buffer, &buf))
    return;
  buffer->tail += buf + sizeof(std::size_t);
  buffer->tail &= buffer->mask;
}

bool push(Buffer *buffer, const char *str, std::size_t lenght) {
  assert(buffer && "buffer not valid");
  if (lenght + sizeof(std::size_t) > buffer->capacity)
    return false;
  char *push_str = new char[lenght + sizeof(std::size_t)];
  create_push_str(push_str, lenght, str);
  for (std::size_t i{}; i < lenght + sizeof(std::size_t); ++i) {
    if (buffer->tail == buffer->head)
      go_next(buffer);
    buffer->messages[buffer->head] = push_str[i];

    ++buffer->head;
    buffer->head &= buffer->mask;
  }

  delete[] push_str;

  return true;
}

bool pop(Buffer *buffer, char *buf, std::size_t buffer_size,
         std::size_t *message_length) {
  assert(buffer && "buffer not valid");
  std::size_t next_size{};
  if (!peek_size(buffer, &next_size))
    return false;
  if (buffer_size < next_size)
    return false;
  *message_length = next_size;
  buffer->tail += sizeof(std::size_t);
  buffer->tail &= buffer->mask;
  for (std::size_t i{}; i < next_size; ++i) {
    buf[i] = buffer->messages[buffer->tail];
    ++buffer->tail;
    buffer->tail &= buffer->mask;
  }
  return true;
}

std::size_t get_size(Buffer *buffer) {
  char buf[sizeof(std::size_t)];
  for (std::size_t i{buffer->tail}, j{}; j < sizeof(std::size_t);
       j++, i = (i + 1) & buffer->mask) {
    buf[j] = buffer->messages[i];
  }
  return *reinterpret_cast<size_t *>(buf);
}

bool peek_size(Buffer *buffer, std::size_t *next_size) {
  assert(buffer && "buffer not valid");
  *next_size = get_size(buffer);
  return true;
}

void destroy(Buffer *buffer) {
  assert(buffer && "buffer not valid");
  delete[] buffer->messages;
  buffer->messages = nullptr;
  buffer->head = buffer->tail = 0;
  buffer->capacity = 0;
}
} // namespace MessageBuffer
