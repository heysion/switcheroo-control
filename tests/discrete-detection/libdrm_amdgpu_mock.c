#include <string.h>
#include <stdint.h>
#include <stdio.h>

#include <amdgpu.h>
#include <amdgpu_drm.h>

enum {
	OTHER_GPU,
	AMDGPU_IAPU,
	AMDGPU_DGPU,
};

/* Mock open(2) so we can test multiple devices configurations */
int
open (const char *pathname,
      int         flags)
{
	if (!strcmp(pathname, "OTHER_GPU"))
		return OTHER_GPU;
	if (!strcmp (pathname, "AMDGPU_IGPU"))
		return AMDGPU_IAPU;
	if (!strcmp (pathname, "AMDGPU_DGPU"))
		return AMDGPU_DGPU;

	return -1;
}

/* open64 may be used for large file support */
int
open64 (const char *pathname,
        int         flags)
{
	return open (pathname, flags);
}

int
amdgpu_device_initialize (int                   fd,
                          uint32_t             *major_version,
                          uint32_t             *minor_version,
                          amdgpu_device_handle *device_handle)
{
	/* Store the fd in the device handle for access in query_info */
	*device_handle = (amdgpu_device_handle)fd;

	if (fd != AMDGPU_DGPU && fd != AMDGPU_IAPU)
		return 1;

	return 0;
}

int
amdgpu_query_info (amdgpu_device_handle device,
                   unsigned             info_id,
                   unsigned             size,
                   void                *value)
{
	struct drm_amdgpu_info_device *device_info = value;

	if (device == AMDGPU_DGPU) {
		device_info->ids_flags = 0;
		return 0;
	}
	if (device == AMDGPU_IAPU) {
		device_info->ids_flags = AMDGPU_IDS_FLAGS_FUSION;
		return 0;
	}

	return 1;
}
