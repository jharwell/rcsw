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
 * \brief Initialize the interval tree specific bits of a BST
 *
 * \param tree The partially constructed interval tree.
 */
RCSW_LOCAL void inttree_init_helper(const struct bstree* tree);

END_C_DECLS

/* \endcond */
