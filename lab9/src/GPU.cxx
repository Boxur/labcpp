#include "GPUDevice.hxx"
#include "GPUTexture.hxx"
#include <iostream>

namespace gpu {

GPUTexture::GPUTexture(GPUDevice &device)
    : gpu_(&device), id_(++device.id_counter_) {
  ++device.counter_;
  std::cout << "Allocating texture: " << id_ << std::endl;
}

GPUTexture::~GPUTexture() {
  if (gpu_ == nullptr)
    return;
  std::cout << "Releasing texture: " << id_ << std::endl;
  --gpu_->counter_;
  gpu_ = nullptr;
  id_ = 0;
}

GPUTexture &GPUTexture::operator=(GPUTexture &&other) {
  GPUTexture::~GPUTexture();
  gpu_ = std::move(other.gpu_);
  id_ = std::move(other.id_);

  other.gpu_ = nullptr;
  other.id_ = 0;
  return *this;
}

// destructor bo robi to samo a ja nie bede pisac 2 razy tego samego kodu
//(tak bylo na wykladzie)
void GPUTexture::release_early() { GPUTexture::~GPUTexture(); }

std::size_t GPUDevice::texture_count() const { return counter_; }

bool GPUDevice::is_allocated(const GPUTexture &texture) const {
  return this == texture.gpu_;
}

} // namespace gpu
