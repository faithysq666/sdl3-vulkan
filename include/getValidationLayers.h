#pragma once

#include "vulkan_extra_types.h"

ValidationLayerList getValidationLayers(void);
void destroyValidationLayerList(ValidationLayerList *list);