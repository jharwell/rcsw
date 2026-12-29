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
#include "rcsw/algorithm/edit_dist.h"

#include <string.h>

#include "rcsw/core/alloc.h"
#include "rcsw/core/flags.h"
#include "rcsw/core/fpc.h"

/*******************************************************************************
 * Private API
 ******************************************************************************/
BEGIN_C_DECLS

/*
 * The cell (i, j) holds the distance between the first i and j elements.
 * The row stride stays fixed as the prefixes get shorter.
 */
static int edit_dist_rec_sub(const struct edit_dist_finder* finder,
                             size_t                         i,
                             size_t                         j,
                             size_t                         stride) {
  int* cell = &finder->memoization[(i * stride) + j];
  if (*cell >= 0) {
    return *cell;
  }
  if (0 == i) {
    return (int)j;
  }
  if (0 == j) {
    return (int)i;
  }

  const uint8_t* a = finder->seq_a;
  const uint8_t* b = finder->seq_b;
  if (finder->cmpe(a + ((i - 1) * finder->elt_size),
                   b + ((j - 1) * finder->elt_size))) {
    *cell = edit_dist_rec_sub(finder, i - 1, j - 1, stride);
  } else {
    int substitute = edit_dist_rec_sub(finder, i - 1, j - 1, stride);
    int remove_one = edit_dist_rec_sub(finder, i - 1, j, stride);
    int insert_one = edit_dist_rec_sub(finder, i, j - 1, stride);
    *cell          = 1 + RCSW_MIN3(substitute, remove_one, insert_one);
  }
  return *cell;
} /* edit_dist_rec_sub() */

static int edit_dist_rec(const struct edit_dist_finder* finder) {
  RCSW_FPC_NV(-1,
              NULL != finder->seq_a,
              NULL != finder->seq_b,
              NULL != finder->memoization);
  size_t m = finder->seq_len(finder->seq_a);
  size_t n = finder->seq_len(finder->seq_b);

  memset(finder->memoization, -1, sizeof(int) * (m + 1) * (n + 1));
  return edit_dist_rec_sub(finder, m, n, n + 1);
}

/**
 * \brief Compute min # of operations to convert A -> B using
 * bottom up dynamic programming.
 *
 * \param a String # 1
 * \param b String # 2
 * \param c The memoization table [strlen(a) x strlen(b)]
 * \param seq_len A callback to determine the length of a sequence.
 * \param cmpe Callback for comparing two elements for equality
 * \param elt_size Size of elements in bytes
 *
 * \return min # of of operations, or -1 if an error occurred
 */
static int edit_dist_iter(const void* a,
                          const void* b,
                          int*        c,
                          size_t (*seq_len)(const void* seq),
                          bool_t (*cmpe)(const void* e1, const void* e2),
                          size_t elt_size) {
  size_t m = seq_len(a);
  size_t n = seq_len(b);

  /* table is (m+1) x (n+1); stride is (n+1) */
  memset(c, -1, (m + 1) * (n + 1) * sizeof(int));

  for (size_t i = 0; i <= m; ++i) {
    for (size_t j = 0; j <= n; ++j) {
      if (0 == i) {
        c[(i * (n + 1)) + j] = (int)j;
      } else if (0 == j) {
        c[(i * (n + 1)) + j] = (int)i;
      } else if (cmpe(((const uint8_t*)a) + ((i - 1) * elt_size),
                      ((const uint8_t*)b) + ((j - 1) * elt_size))) {
        c[(i * (n + 1)) + j] = c[((i - 1) * (n + 1)) + (j - 1)];
      } else {
        c[(i * (n + 1)) + j] =
          1 + RCSW_MIN3(c[((i - 1) * (n + 1)) + (j - 1)], /* substitute */
                        c[((i - 1) * (n + 1)) + j],       /* delete */
                        c[(i * (n + 1)) + (j - 1)]);      /* insert */
      }
    }
  }

  return c[(m * (n + 1)) + n];
}

/*******************************************************************************
 * Public API
 ******************************************************************************/
status_t edit_dist_init(struct edit_dist_finder* finder,
                        const void*              a,
                        const void*              b,
                        size_t                   elt_size,
                        bool_t (*cmpe)(const void* e1, const void* e2),
                        size_t (*seq_len)(const void* seq)) {
  RCSW_FPC_NV(ERROR,
              NULL != finder,
              NULL != a,
              NULL != b,
              elt_size > 0,
              NULL != cmpe,
              NULL != seq_len);
  finder->seq_a    = a;
  finder->seq_b    = b;
  finder->elt_size = elt_size;
  finder->cmpe     = cmpe;
  finder->seq_len  = seq_len;

  size_t n_elts1 = finder->seq_len(a) + 1;
  size_t n_elts2 = finder->seq_len(b) + 1;
  finder->memoization =
    rcsw_alloc(NULL, n_elts1 * n_elts2 * sizeof(int), RCSW_NONE);
  RCSW_CHECK_PTR(finder->memoization);

  return OK;

error:
  edit_dist_destroy(finder);
  return ERROR;
} /* edit_dist_init() */

void edit_dist_destroy(struct edit_dist_finder* finder) {
  RCSW_FPC_V(NULL != finder);

  rcsw_free(finder->memoization, RCSW_NONE);
} /* edit_dist_destroy() */

int edit_dist_find(struct edit_dist_finder* finder, enum exec_type type) {
  RCSW_FPC_NV(-1, NULL != finder);
  switch (type) {
    case EXEC_REC:
      return edit_dist_rec(finder);
    case EXEC_ITER:
      return edit_dist_iter(finder->seq_a,
                            finder->seq_b,
                            finder->memoization,
                            finder->seq_len,
                            finder->cmpe,
                            finder->elt_size);
    default:
      return -1;
  } /* switch() */
} /* edit_dist_find() */

END_C_DECLS
