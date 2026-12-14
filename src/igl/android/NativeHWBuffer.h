/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#pragma once

// @fb-only
// @fb-only

#include <cstddef>
#include <cstdint>
#include <igl/IGLConfig.h>
#include <igl/IGLFolly.h>

#if defined(IGL_ANDROID_HWBUFFER_SUPPORTED)

#if !defined(AHARDWAREBUFFER_FORMAT_YCbCr_420_SP_VENUS)
#define AHARDWAREBUFFER_FORMAT_YCbCr_420_SP_VENUS 0x7FA30C06
#endif

#if !defined(COLOR_QCOM_FORMATYUV420PackedSemiPlanar32m)
#define COLOR_QCOM_FORMATYUV420PackedSemiPlanar32m 0x7FA30C04
#endif

#include "AHardwareBufferFunctionTable.h"
#include <android/hardware_buffer.h>
#include <igl/Texture.h>
#include <igl/TextureFormat.h>

namespace igl::android {

class INativeHWTextureBuffer {
 public:
  INativeHWTextureBuffer(std::shared_ptr<AHardwareBufferFunctionTable> funcTable) : funcTable_(funcTable) {}

  struct LockGuard {
   public:
    ~LockGuard();

    LockGuard(const LockGuard&) = delete;
    LockGuard(LockGuard&& g) noexcept;

   private:
    friend class INativeHWTextureBuffer;

    LockGuard(const INativeHWTextureBuffer* IGL_NONNULL hwBufferOwner = nullptr);

    const INativeHWTextureBuffer* IGL_NULLABLE hwBufferOwner_;
  };

  struct RangeDesc : TextureRangeDesc {
    size_t stride = 0;
  };

  virtual ~INativeHWTextureBuffer() {
    if (hwBuffer_ != nullptr) {
      funcTable_->AHardwareBuffer_release(hwBuffer_);
      hwBuffer_ = nullptr;
    }
  }

  Result createWithHWBuffer(AHardwareBuffer* IGL_NULLABLE buffer);
  /// `dataSpace` is the buffer's Android dataspace as AImage_getDataSpace() reports it, or 0 when
  /// unknown.
  Result createWithHWBuffer(AHardwareBuffer* IGL_NULLABLE buffer, int32_t dataSpace);

  Result createHWBuffer(const TextureDesc& desc, bool hasStorageAlready, bool surfaceComposite, bool isVulkanQualcomm);

  [[nodiscard]] LockGuard lockHWBuffer(std::byte * IGL_NULLABLE * IGL_NONNULL dst,
                                       RangeDesc& outRange,
                                       Result* IGL_NULLABLE outResult) const;

  Result lockHWBuffer(std::byte * IGL_NULLABLE * IGL_NONNULL dst, RangeDesc& outRange) const;
  Result unlockHWBuffer() const;

  [[nodiscard]] AHardwareBuffer* IGL_NULLABLE getHardwareBuffer() const;

  [[nodiscard]] TextureDesc getTextureDesc() const;

  [[nodiscard]] void* getCpuReadMemoryAddress() const;

  /// Returns the row stride (bytes per row) of the CPU-visible mapping returned
  /// by getCpuReadMemoryAddress(). AHardwareBuffer drivers commonly pad the row
  /// stride for hardware-alignment reasons (e.g. 64-pixel alignment on Mali /
  /// Adreno), so this is NOT necessarily width * bytesPerPixel. Returns 0 if
  /// the backing hardware buffer is not available.
  [[nodiscard]] size_t getCpuReadBytesPerRow() const;

 protected:
  Result uploadToHWBuffer(const TextureFormatProperties& props,
                          const TextureRangeDesc& range,
                          const void* IGL_NULLABLE data,
                          size_t bytesPerRow) const;
  virtual Result createTextureInternal(AHardwareBuffer* IGL_NULLABLE buffer) = 0;
  AHardwareBuffer* IGL_NULLABLE hwBuffer_ = nullptr;
  TextureDesc textureDesc_;
  mutable void * cpuReadMemoryAddress_ = nullptr;
  std::shared_ptr<AHardwareBufferFunctionTable> funcTable_ = nullptr;
  // The dataspace passed to createWithHWBuffer(), for createTextureInternal(); 0 when unknown.
  int32_t dataSpace_{0};
};

// utils

uint32_t getNativeHWFormat(TextureFormat iglFormat);
uint32_t getNativeHWBufferUsage(const TextureDesc& desc, bool isVulkanQualcomm);

TextureFormat getIglFormat(uint32_t nativeFormat);
TextureDesc::TextureUsage getIglBufferUsage(uint64_t nativeUsage);

Result allocateNativeHWBuffer(AHardwareBufferFunctionTable* IGL_NONNULL funcTable,
                              const TextureDesc& desc,
                              bool surfaceComposite,
                              bool isVulkanQualcomm,
                              AHardwareBuffer* IGL_NULLABLE* IGL_NONNULL buffer);

} // namespace igl::android

#endif // defined(IGL_ANDROID_HWBUFFER_SUPPORTED)
