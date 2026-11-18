#ifndef MESSAGE_BUFFER_HXX_
#define MESSAGE_BUFFER_HXX_
#include <cstddef>

namespace MessageBuffer {

// string ring buffer
//
// Iterface:
// ...
// ...
// sth idk i dont wanna do this
struct Buffer {
  char *messages;
  std::size_t capacity;
  std::size_t head;
  std::size_t tail;
  std::size_t mask;
};

// inits buffer
bool init(Buffer *buffer, std::size_t capacity);

// pushes into buffer
bool push(Buffer *buffer, const char *str, std::size_t length);

// pops from buffer
bool pop(Buffer *buffer, char *buf, std::size_t buffer_size,
         std::size_t *message_length);

// peeks size of buffer
bool peek_size(Buffer *buffer, std::size_t *next_size);

// destroys buffer
void destroy(Buffer *buffer);

} // namespace MessageBuffer

#endif
