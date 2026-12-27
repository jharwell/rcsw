/**
 * \file
 *
 * \copyright 2017 John Harwell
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
#include "rcsw/core/core.h"
#include "rcsw/ds/bstree.h"

/*******************************************************************************
 * Private API
 ******************************************************************************/
BEGIN_C_DECLS

/**
 * \brief Insert a new data into a BST
 *
 * This should NEVER be called by an application--for internal use only.
 *
 * \param tree The BST handle
 * \param key The key of the data to insert
 * \param data The data to insert
 * \param node_size The size of the nodes in the tree, in bytes
 *
 * \return \ref status_t
 */
RCSW_LOCAL status_t bstree_insert_internal(struct bstree* tree,
                                           void*          key,
                                           void*          data,
                                           size_t         node_size);

/**
 * \brief Initialize a binary search (or related) tree, which may have different
 * node sizes.
 *
 * This should NEVER be called by an application--for internal use only.
 *
 * \param tree_in Caller storage for the handle, used only if \ref
 *                RCSW_NOALLOC_HANDLE is passed; ignored (may be NULL)
 *                otherwise. See \rcswdoc{concepts/memory-model}.
 *
 * \param params Initialization parameters
 *
 * \param node_size The size of the nodes in the tree, in bytes
 *
 * \return The initialized tree, or NULL if an error occurred
 */
RCSW_LOCAL struct bstree* bstree_init_internal(struct bstree* tree_in,
                                               const struct bstree_config* params,
                                               size_t node_size) RCSW_WUR;

END_C_DECLS

/* \endcond */
