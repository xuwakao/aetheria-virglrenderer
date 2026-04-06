/*
 * Copyright 2020 Google LLC
 * SPDX-License-Identifier: MIT
 */

#ifndef VKR_DEVICE_MEMORY_H
#define VKR_DEVICE_MEMORY_H

#include "vkr_common.h"

struct gbm_bo;

struct vkr_device_memory {
   struct vkr_object base;

   struct vkr_device *device;
   uint32_t property_flags;
   uint32_t valid_fd_types;

   /* gbm bo backing non-external mappable memory */
   struct gbm_bo *gbm_bo;

   /* udmabuf backing non-external mappable memory */
   int udmabuf_fd;

   uint64_t allocation_size;
   uint32_t memory_type_index;

   bool exported;

#ifdef __APPLE__
   /* macOS SHM export: host VkDeviceMemory mapped + shared memory fd */
   void *shm_ptr;   /* mmap of the shmem fd */
   void *host_ptr;  /* vkMapMemory result */
   size_t shm_size;
#endif
};
VKR_DEFINE_OBJECT_CAST(device_memory, VK_OBJECT_TYPE_DEVICE_MEMORY, VkDeviceMemory)

void
vkr_context_init_device_memory_dispatch(struct vkr_context *ctx);

void
vkr_device_memory_release(struct vkr_device_memory *mem);

bool
vkr_device_memory_export_blob(struct vkr_device_memory *mem,
                              uint64_t blob_size,
                              uint32_t blob_flags,
                              struct virgl_context_blob *out_blob);

#ifdef __APPLE__
void vkr_apple_register_host_ptr(uint32_t res_id, void *ptr, uint64_t size);
void vkr_apple_unregister_host_ptr(uint32_t res_id);
void *vkr_apple_lookup_host_ptr(uint32_t res_id, uint64_t *out_size);
#endif

#endif /* VKR_DEVICE_MEMORY_H */
