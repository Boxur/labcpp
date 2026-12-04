#pragma once

#include <utility>

namespace gpu {

class GPUDevice;

struct GPUTexture {
  friend class GPUDevice;

public:
  /* @brief Constructor that takes a device for intrusive counting purposes */
  GPUTexture(GPUDevice &gpu);

  /* @brief Move constructor */
  GPUTexture(GPUTexture &&texture)
      : gpu_(std::move(texture.gpu_)), id_(std::move(texture.id_)) {
    texture.gpu_ = nullptr;
    texture.id_ = 0;
  }

  /* @brief Destructor */
  ~GPUTexture();

  /* @brief move operator = */
  GPUTexture &operator=(GPUTexture &&other);

  /* @brief calls the destructor early */
  void release_early();

  /* @brief Idk its a default spaceship operator figure it out ueself */
  auto operator<=>(const GPUTexture &other) const = default;

private:
  GPUDevice *gpu_;
  std::size_t id_;
};

} // namespace gpu
