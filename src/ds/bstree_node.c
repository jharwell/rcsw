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
#include "rcsw/ds/bstree_node.h"

#include <stddef.h>
#include <string.h>

#include "ds/allocm_internal.h"
#include "ds/bstree_node_internal.h"
#include "ds/inttree_node.h"
#include "ds/ostree_node.h"
#include "rcsw/core/alloc.h"
#include "rcsw/ds/allocm.h"

BEGIN_C_DECLS

/*
 * Nodes for all tree variants are carved out of the same caller-provided node
 * array (RCSW_NOALLOC_META) with a stride of sizeof(struct bstree_node), and
 * the *_meta_space() helpers size it that way.
 */
_Static_assert(sizeof(struct inttree_node) == sizeof(struct bstree_node),
               "inttree_node must be the same size as bstree_node");
_Static_assert(sizeof(struct ostree_node) == sizeof(struct bstree_node),
               "ostree_node must be the same size as bstree_node");

/*
 * The generic bstree code accesses ostree/inttree nodes through a
 * struct bstree_node*, so every member they share must be at the same offset,
 * and the variant-specific trailing member (count/max_high) must overlay
 * bstree_node.tmp. With natural alignment (no packing) the layout follows from
 * the platform ABI; these checks make any mismatch a build error instead of
 * silent corruption.
 */
#define BSTREE_NODE_SAME_OFFSET(TYPE, MEMBER, BST_MEMBER)                      \
  _Static_assert(                                                              \
    offsetof(struct TYPE, MEMBER) == offsetof(struct bstree_node, BST_MEMBER), \
    #TYPE "." #MEMBER " must overlay bstree_node." #BST_MEMBER)

BSTREE_NODE_SAME_OFFSET(ostree_node, key, key);
BSTREE_NODE_SAME_OFFSET(ostree_node, data, data);
BSTREE_NODE_SAME_OFFSET(ostree_node, left, left);
BSTREE_NODE_SAME_OFFSET(ostree_node, right, right);
BSTREE_NODE_SAME_OFFSET(ostree_node, parent, parent);
BSTREE_NODE_SAME_OFFSET(ostree_node, red, red);
BSTREE_NODE_SAME_OFFSET(ostree_node, count, tmp);

BSTREE_NODE_SAME_OFFSET(inttree_node, key, key);
BSTREE_NODE_SAME_OFFSET(inttree_node, data, data);
BSTREE_NODE_SAME_OFFSET(inttree_node, left, left);
BSTREE_NODE_SAME_OFFSET(inttree_node, right, right);
BSTREE_NODE_SAME_OFFSET(inttree_node, parent, parent);
BSTREE_NODE_SAME_OFFSET(inttree_node, red, red);
BSTREE_NODE_SAME_OFFSET(inttree_node, max_high, tmp);

#undef BSTREE_NODE_SAME_OFFSET

/*******************************************************************************
 * Private Functions
 ******************************************************************************/
/**
 * \brief Deallocate a datablock
 */
static void bstree_node_datablock_dealloc(const struct bstree* const tree,
                                          dptr_t*                    datablock) {
  if (datablock == NULL) {
    return;
  }
  if (tree->cfg.flags & RCSW_NOALLOC_DATA) {
    size_t idx =
      (size_t)((uint8_t*)datablock - (uint8_t*)tree->space.datablocks) /
      tree->cfg.elt_size;

    allocm_free(tree->space.db_map, idx);
  } else {
    rcsw_free(datablock, RCSW_NONE);
  }
} /* bstree_node_datablock_dealloc() */

/**
 * \brief Allocate a datablock for a BST node
 *
 * \param tree The BST handle
 *
 * \return The allocated datablock, or NULL if no valid block could be found
 */
static void* bstree_node_datablock_alloc(const struct bstree* const tree) {
  void* datablock = NULL;

  if (tree->cfg.flags & RCSW_NOALLOC_DATA) {
    int alloc_idx = allocm_alloc(tree->space.db_map);
    RCSW_CHECK(-1 != alloc_idx);
    datablock =
      (uint8_t*)tree->space.datablocks + ((size_t)alloc_idx * tree->cfg.elt_size);
  } else {
    datablock = rcsw_alloc(NULL, tree->cfg.elt_size, RCSW_NONE);
    RCSW_CHECK_PTR(datablock);
  }

  return datablock;

error:
  return NULL;
} /* bstree_node_datablock_alloc() */

/**
 * \brief Allocate a node in a bstree
 *
 * Not necessarily a bstree_node--could be an RB node, for example, hence
 * the size parameter. Note that although the return type is a
 * bstree_node*, the actual amount of space allocated could be more.
 *
 * \param tree The BST handle
 * \param node_size Size of the node to create in bytes
 *
 * \return The allocated bstree_node, or NULL if no suitable node was found
 */
static struct bstree_node* bstree_node_alloc(const struct bstree* const tree,
                                             size_t node_size) {
  struct bstree_node* node = NULL;

  if (tree->cfg.flags & RCSW_NOALLOC_META) {
    int alloc_idx = allocm_alloc(tree->space.node_map);
    RCSW_CHECK(-1 != alloc_idx);
    node = tree->space.nodes + alloc_idx;
  } else {
    node = rcsw_alloc(NULL, node_size, RCSW_NONE);
    RCSW_CHECK_PTR(node);
  }

  return node;

error:
  return NULL;
} /* bstree_node_alloc() */

/**
 * \brief Deallocate a node in a BST
 *
 * \param tree The BST handle
 * \param node The node to deallocate
 */
static void bstree_node_dealloc(const struct bstree* const tree,
                                struct bstree_node*        node) {
  if (tree->cfg.flags & RCSW_NOALLOC_META) {
    ptrdiff_t idx = node - tree->space.nodes;
    allocm_free(tree->space.node_map, (size_t)idx);
  } else {
    rcsw_free(node, RCSW_NONE);
  }
} /* bstree_node_dealloc() */

/*******************************************************************************
 * Private API
 ******************************************************************************/
struct bstree_node* bstree_node_create(const struct bstree* const tree,
                                       struct bstree_node* const  parent,
                                       const void* const          key_in,
                                       const void* const          data_in,
                                       size_t                     node_size) {
  /* get space for the node */
  struct bstree_node* node = bstree_node_alloc(tree, node_size);
  RCSW_CHECK_PTR(node);

  /* get space for the datablock */
  node->data = bstree_node_datablock_alloc(tree);
  RCSW_CHECK_PTR(node->data);

  /*
   * Data may be NULL if creating the dummy root node
   */
  if (NULL != data_in) {
    ds_elt_copy(node->data, data_in, tree->cfg.elt_size);
  }

  /*
   * Key may be NULL if creating the dummy root node
   */
  if (NULL != key_in) {
    /* copy the key */
    memcpy(&node->key, key_in, RCSW_BSTREE_NODE_KEYSIZE);
  }

  /* create linkage; color is meaningful only for red-black trees, but is
   * copied when nodes move, so it is always initialized */
  node->parent = parent;
  node->left   = tree->nil;
  node->right  = tree->nil;
  node->red    = false;

  return node;

error:
  bstree_node_destroy(tree, node);
  return NULL;
} /* bstree_node_create() */

int bstree_node_destroy(const struct bstree* const tree,
                        struct bstree_node*        node) {
  RCSW_FPC_NV(0, NULL != node);

  /* deallocate data block */
  bstree_node_datablock_dealloc(tree, node->data);
  node->data = NULL;

  /* deallocate node */
  bstree_node_dealloc(tree, node);
  return 0;
} /* bstree_node_destroy() */

int bstree_traverse_nodes_preorder(struct bstree* const      tree,
                                   struct bstree_node* const node,
                                   int (*cb)(const struct bstree* const tree,
                                             struct bstree_node* const  node)) {
  int rc = cb(tree, node);
  RCSW_CHECK(rc == 0);

  if (node->left != tree->nil) { /* recurse and operate on left subtree */
    rc = bstree_traverse_nodes_preorder(tree, node->left, cb);
    RCSW_CHECK(rc == 0);
  }
  if (node->right != tree->nil) { /* recurse and operate on right subtree */
    rc = bstree_traverse_nodes_preorder(tree, node->right, cb);
    RCSW_CHECK(rc == 0);
  }
  return 0;

error:
  return rc;
} /* bstree_traverse_nodes_preorder() */

int bstree_traverse_nodes_inorder(struct bstree* const      tree,
                                  struct bstree_node* const node,
                                  int (*cb)(const struct bstree* const tree,
                                            struct bstree_node* const  node)) {
  int rc = 0;
  if (node->left != tree->nil) { /* recurse and operate on left subtree */
    rc = bstree_traverse_nodes_inorder(tree, node->left, cb);
    RCSW_CHECK(rc == 0);
  }
  rc = cb(tree, node);
  RCSW_CHECK(rc == 0);
  if (node->right != tree->nil) { /* recurse and operate on right subtree */
    rc = bstree_traverse_nodes_inorder(tree, node->right, cb);
    RCSW_CHECK(rc == 0);
  }
  return 0;

error:
  return rc;
} /* bstree_traverse_nodes_inorder() */

int bstree_traverse_nodes_postorder(struct bstree* const      tree,
                                    struct bstree_node* const node,
                                    int (*cb)(const struct bstree* const tree,
                                              struct bstree_node* const  node)) {
  tree->depth++;
  int rc = 0;
  if (node->left != tree->nil) { /* recurse and operate on left subtree */
    rc = bstree_traverse_nodes_postorder(tree, node->left, cb);
    RCSW_CHECK(rc == 0);
    tree->depth--;
  }

  if (node->right != tree->nil) { /* recurse and operate on right subtree */
    rc = bstree_traverse_nodes_postorder(tree, node->right, cb);
    tree->depth--;
    RCSW_CHECK(rc == 0);
  }

  return cb(tree, node);
error:
  return rc;
} /* bstree_traverse_nodes_postorder() */

int bstree_node_print(const struct bstree* const tree, /* parent tree */
                      struct bstree_node* const  node) {
  tree->cfg.printe(node->data);
  return 0;
} /* bstree_node_print() */

void bstree_node_rotate_left(struct bstree* const tree,
                             struct bstree_node*  node) {
  struct bstree_node* child;

  child       = node->right; /* hold reference to node's right child */
  node->right = child->left; /* hold reference to node's left child */

  /* if left child exists, reset parent to node */
  if (child->left != tree->nil) {
    child->left->parent = node;
  }
  child->parent = node->parent;

  /* node was left child of parent; make new left child */
  if (node == node->parent->left) {
    node->parent->left = child;
  } else { /* node was right child of parent; make new right child */
    node->parent->right = child;
  }
  child->left  = node;
  node->parent = child;

  /*
   * Update the auxiliary field for interval trees. This needs to be done
   * here, during the red-black fixup phase for insert/delete, in addition to
   * being done traveling from the inserted/deleted node up to the root of the
   * tree, to maintain the auxiliary fields properly for nodes that have been
   * rotated.
   */
  if (tree->cfg.flags & RCSW_DS_BSTREE_INT) {
    inttree_node_update_max((struct inttree_node*)node);
    inttree_node_update_max((struct inttree_node*)child);
  } else if (tree->cfg.flags & RCSW_DS_BSTREE_OS) {
    ostree_node_update_count((struct ostree_node*)node);
    ostree_node_update_count((struct ostree_node*)child);
  }
} /* bstree_node_rotate_left() */

void bstree_node_rotate_right(struct bstree* const tree,
                              struct bstree_node*  node) {
  struct bstree_node* child;
  child = node->left; /* hold reference to node's left child */

  /* move tmp's right child to left child of node */
  node->left = child->right;

  /* if right child exists, reset parent to node */
  if (child->right != tree->nil) {
    child->right->parent = node;
  }
  child->parent = node->parent;

  /* node was left child of parent; make new left child */
  if (node == node->parent->left) {
    node->parent->left = child;
  } else { /* node was right child of parent; make new right child */
    node->parent->right = child;
  }
  child->right = node;
  node->parent = child;

  /*
   * Update the auxiliary field for interval trees. This needs to be done
   * here, during the red-black fixup phase for insert/delete, in addition to
   * being done traveling from the inserted/deleted node up to the root of the
   * tree, to maintain the auxiliary fields properly for nodes that have been
   * rotated.
   */
  if (tree->cfg.flags & RCSW_DS_BSTREE_INT) {
    inttree_node_update_max((struct inttree_node*)node);
    inttree_node_update_max((struct inttree_node*)child);
  } else if (tree->cfg.flags & RCSW_DS_BSTREE_OS) {
    ostree_node_update_count((struct ostree_node*)node);
    ostree_node_update_count((struct ostree_node*)child);
  }
} /* bstree_node_rotate_right() */

struct bstree_node* bstree_node_successor(const struct bstree* const tree,
                                          const struct bstree_node*  node) {
  struct bstree_node* succ = node->right;
  if (node->right != tree->nil) {
    while (succ->left != tree->nil) {
      succ = succ->left;
    } /* while() */
  } else {
    /* No right child, move up until we find it or hit the root */
    for (succ = node->parent; node == succ->right; succ = succ->parent) {
      node = succ;
    } /* for() */
    if (succ == tree->root) {
      succ = tree->nil;
    }
  }
  return succ;
} /* bstree_node_successor() */

/*******************************************************************************
 * Public API
 ******************************************************************************/
size_t bstree_node_height(const struct bstree* const      tree,
                          const struct bstree_node* const node) {
  /*
   * Sentinel to detect when we have fallen off the tree
   */
  if (node->parent == node || node->left == node || node->right == node) {
    return 0;
  }
  size_t height_l = bstree_node_height(tree, node->left);
  size_t height_r = bstree_node_height(tree, node->right);

  return (RCSW_MAX(height_l, height_r) + 1);
} /* bstree_node_height() */

END_C_DECLS
