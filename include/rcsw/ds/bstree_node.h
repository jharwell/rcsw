/**
 * \file
 *
 * \copyright 2017 John Harwell
 *
 * SPDX-License-Identifier: MIT
 *
 * \ingroup ds
 *
 * \brief Binary search tree node operations.
 */

#pragma once

/*******************************************************************************
 * Includes
 ******************************************************************************/
#include <stddef.h>

#include "rcsw/core/compilers.h"
#include "rcsw/ds/bstree.h"

/*******************************************************************************
 * Public API
 ******************************************************************************/
BEGIN_C_DECLS

/**
 * \brief Get the height of a binary search tree anchored at a node
 *
 * \param tree The BST handle.
 * \param node The root of the subtree to get the height of.
 *
 * \return The height or 0 if the node is NULL
 */
RCSW_API size_t bstree_node_height(const struct bstree*      tree,
                                   const struct bstree_node* node) RCSW_PURE;

END_C_DECLS
