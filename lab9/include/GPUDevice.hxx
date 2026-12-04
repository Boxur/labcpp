#pragma once

#include <cstddef>

namespace gpu {

struct GPUTexture;

/* @brief Device managing textures */
class GPUDevice {
  friend struct GPUTexture;

public:
  /* @brief Getter for texture count */
  size_t texture_count() const;

  /* @brief Checks if given texture is allocated on this device */
  bool is_allocated(const GPUTexture &texture) const;

private:
  std::size_t counter_{};
  std::size_t id_counter_{};
};

} // namespace gpu
