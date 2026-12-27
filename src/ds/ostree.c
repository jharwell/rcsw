/**
 * \file
 *
 * \copyright 2017 John Harwell
 *
 * SPDX-License-Identifier: MIT
 */

/*******************************************************************************
 * Includes
 ******************************************************************************/
#include "rcsw/ds/ostree.h"

#include <limits.h>

#include "ds/bstree_internal.h"
#include "ds/ostree_internal.h"
#include "ds/ostree_node.h"
#include "rcsw/core/fpc.h"
#include "rcsw/er/client.h"

BEGIN_C_DECLS
/*******************************************************************************
 * Private API
 ******************************************************************************/
struct bstree* ostree_init(struct bstree*              tree_in,
                           const struct bstree_config* params) {
  RCSW_FPC_NV(NULL, NULL != params);
  /* Don't modify the caller's config: an OS-tree is always a red-black tree
   * maintaining subtree counts */
  struct bstree_config config = *params;
  config.flags |= RCSW_DS_BSTREE_OS | RCSW_DS_BSTREE_RB;
  return bstree_init_internal(tree_in, &config, sizeof(struct ostree_node));
}

status_t ostree_insert(struct bstree* tree, void* const key, void* const data) {
  return bstree_insert_internal(tree, key, data, sizeof(struct ostree_node));
}

/*******************************************************************************
 * Public API
 ******************************************************************************/
void ostree_init_helper(struct bstree* const tree) {
  ((struct ostree_node*)tree->root)->count = 0;
  ((struct ostree_node*)tree->nil)->count  = 0;
  *(char*)tree->root->data                 = (char)0xCC;
  *(char*)tree->nil->data                  = (char)0xCD;
} /* ostree_init_helper() */

struct ostree_node* ostree_select(const struct bstree* const tree,
                                  struct ostree_node* const  node_in,
                                  int                        i) {
  RCSW_FPC_NV(NULL,
              NULL != tree,
              NULL != node_in,
              !bstree_isempty(tree),
              i <= (int)bstree_size(tree) - 1);

  if (node_in == (struct ostree_node*)tree->nil) {
    return NULL;
  }

  struct ostree_node* node = (struct ostree_node*)node_in;
  int                 k    = node->left->count;
  if (i == k) {
    return node;
  }
  if (i < k) {
    return ostree_select(tree, node->left, i);
  }
  return ostree_select(tree, node->right, i - (k + 1));

} /* ostree_select() */

int ostree_rank(const struct bstree* const      tree,
                const struct ostree_node* const node) {
  RCSW_FPC_NV(-1, NULL != tree, NULL != node);
  int                       r = node->left->count;
  const struct ostree_node* y = node;

  while (y != (struct ostree_node*)tree->root) {
    if (y == y->parent->right) {
      r += y->parent->left->count + 1;
    }
    y = y->parent;
  } /* while() */
  return r;
} /* ostree_rank() */

END_C_DECLS
