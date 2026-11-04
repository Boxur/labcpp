#ifndef STACK_H_
#define STACK_H_
#include <cstdio>
#include <cstdlib>

/**
 * @brief A stack data structure
 *
 * Holds the data, size and capacity
 **/
struct Stack {
  int *data;
  unsigned int size;
  unsigned int capacity;
};

/**
 * @brief Check if the stack pointer is a valid pointer
 *
 *  Exits on failure
 *
 * @param stack A stack pointer to be checked
 **/
static void check_stack(Stack *stack) {
  if (!stack) {
    printf("Invalid stack pointer\n");
    exit(EXIT_FAILURE);
  }
}

/**
 * @brief initalizes the stack with a given initial capacity
 *
 * @param stack A pointer to the stack to init
 * @param cap The capacity to initialy give the stack
 *
 **/
void stack_init(Stack *stack, unsigned int cap) {
  check_stack(stack);
  stack->data = static_cast<int *>(std::malloc(cap * sizeof(int)));
  if (!stack->data) {
    printf("Failed to allocate memory\n");
    exit(EXIT_FAILURE);
  }
  stack->capacity = cap;
  stack->size = 0;
}

/**
 * @brief prints the status of the stack
 *
 * Status contains the size and capacity
 *
 * @param stack A pointer to the stack to print status
 **/
void stack_print_status(Stack *stack) {
  check_stack(stack);
  printf("size=%d, capacity=%d\n", stack->size, stack->capacity);
}

/**
 * @brief Pushes a value on to the stack
 *
 * @param stack A pointer to the stack to push onto
 * @param value The value to push
 **/
void stack_push(Stack *stack, int value) {
  check_stack(stack);
  if (stack->size == stack->capacity) {
    if (stack->capacity == 0)
      stack->capacity = 1;
    else
      stack->capacity = stack->capacity * 2;
    int *temp = static_cast<int *>(
        std::realloc(stack->data, stack->capacity * sizeof(int)));
    if (!temp) {
      printf("Failed to reallocate data\n");
      exit(EXIT_FAILURE);
    }
    stack->data = temp;
  }
  (stack->data)[stack->size++] = value;
}

/**
 * @brief pops a value off the stack
 *
 * Exits when there are no elements on the stack
 *
 * @param stack A pointer to the stack to pop from
 * @returns The popped value
 **/
int stack_pop(Stack *stack) {
  check_stack(stack);
  if (stack->size == 0) {
    printf("Not enough elements to pop\n");
    exit(EXIT_FAILURE);
  }
  return stack->data[--stack->size];
}

/**
 * @brief checks if the stack is empty
 *
 * @param stack A pointer to the stack to check
 * @returns true if stack is empty, false if stack is not empty
 **/
bool stack_is_empty(Stack *stack) {
  check_stack(stack);
  return stack->size == 0;
}

/**
 * @brief destroys the stack
 *
 * Protects from a double free
 *
 * @param stack A pointer to the stack to free
 **/
void stack_destroy(Stack *stack) {
  check_stack(stack);
  if (!stack->data)
    return;
  std::free(stack->data);
  stack->data = nullptr;
}

#endif
