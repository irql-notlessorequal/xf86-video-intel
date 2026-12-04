#ifndef INTEL_DRI3_H
#define INTEL_DRI3_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "intel_driver.h"

static inline bool
intel_dri3_list_formats(const struct intel_device_info *info,
						uint32_t *num_formats, uint32_t **formats)
{
	*num_formats = 0;
	*formats = NULL;

	if (!info || !info->formats)
		return true;

	*formats = malloc(info->formats * sizeof(**formats));
	if (!*formats)
		return false;

	for (unsigned int i = 0; i < info->formats; i++)
		(*formats)[i] = info->format_info[i].format;

	*num_formats = info->formats;
	return true;
}

static inline bool
intel_dri3_list_modifiers(const struct intel_device_info *info, uint32_t format,
			  			  uint32_t *num_modifiers, uint64_t **modifiers)
{
	const struct intel_format_info *entry;
	uint32_t count = 0;

	*num_modifiers = 0;
	*modifiers = NULL;

	if (!info)
		return false;

	entry = get_format(info, format);
	if (!entry)
		return false;

	while (entry->modifiers[count] != INVALID_MOD)
		count++;
	if (!count)
		return true;

	*modifiers = malloc(count * sizeof(**modifiers));
	if (!*modifiers)
		return false;

	memcpy(*modifiers, entry->modifiers, count * sizeof(**modifiers));
	*num_modifiers = count;
	return true;
}

#endif
