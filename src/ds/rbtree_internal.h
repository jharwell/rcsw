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
#include "rcsw/core/compilers.h"
#include "rcsw/ds/bstree.h"

/*******************************************************************************
 * Private API
 ******************************************************************************/
BEGIN_C_DECLS

/**
 *  \brief Peform rotations and change colors to restore red-black properties
 *  after a node is deleted.
 *
 *  The algorithm is from _Introduction_To_Algorithms_
 *
 * \param tree The rbtree handle.
 * \param node The parent (or successor) of the node that was deleted.
 *
 */
RCSW_LOCAL void rbtree_delete_fixup(struct bstree*      tree,
                                    struct bstree_node* node);

/**
 * \brief  Fix up tree structure after an insertion
 *
 * \param tree The rbtree handle.
 * \param node The parent the node that was inserted.
 */
RCSW_LOCAL void rbtree_insert_fixup(struct bstree*      tree,
                                    struct bstree_node* node);

END_C_DECLS

/* \endcond */
