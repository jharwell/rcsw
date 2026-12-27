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
 * \brief Initialize the order-statistic tree specific bits of a BST.
 *
 * \param tree The ostree handle.
 */
RCSW_LOCAL void ostree_init_helper(struct bstree* tree);

END_C_DECLS

/* \endcond */
