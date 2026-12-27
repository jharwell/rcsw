/**
 * \file
 *
 * \copyright 2023 John Harwell
 *
 * SPDX-License-Identifier: MIT
 *
 * \cond INTERNAL
 */

#pragma once

/*******************************************************************************
 * Includes
 ******************************************************************************/
#include <stddef.h>

#include "rcsw/core/compilers.h"
#include "rcsw/ds/allocm.h"

/*******************************************************************************
 * Private API
 ******************************************************************************/
BEGIN_C_DECLS

/**
 * \brief Initialize an allocation map, marking all \p n_blocks blocks as free.
 *
 * \p map must have room for \ref allocm_map_bytes() bytes.
 */
RCSW_LOCAL void allocm_init(struct allocm_entry* map, size_t n_blocks);

/**
 * \brief Allocate a free block.
 *
 * \return Index of the allocated block, or -1 if all blocks are in use.
 */
RCSW_LOCAL int allocm_alloc(struct allocm_entry* map);

/**
 * \brief Return a block to the free list.
 *
 * Freeing a block which is not currently allocated has no effect.
 */
RCSW_LOCAL void allocm_free(struct allocm_entry* map, size_t index);

END_C_DECLS

/* \endcond */
