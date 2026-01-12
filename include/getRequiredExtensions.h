#pragma once

#include "vulkan_extra_types.h"

#ifdef NDEBUG
#define ENABLE_VALIDATION_LAYERS 0
#else
#define ENABLE_VALIDATION_LAYERS 1
#endif

ExtensionList getRequiredExtensions(void);

void destroyExtensionList(ExtensionList *list);