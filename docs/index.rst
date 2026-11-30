.. SPDX-License-Identifier: MIT

.. _main:

.. _index:

==================================
Reusable C Software (RCSW) Library
==================================

RCSW is a C11 library of building blocks (data structures, algorithms,
synchronization, logging, and the small runtime pieces an embedded project
ends up writing for itself) that runs everywhere from a bare-metal bootloader
with no heap and no libc to a multithreaded Linux application.

Its defining feature is that **you decide where the memory comes from.** Every
module that owns memory can take its handle, its element storage, and its
bookkeeping from the caller instead of ``malloc()``, independently. The same
linked list, hashmap, or memory pool code works with a heap on Linux and
entirely from static buffers on a microcontroller.
:ref:`library/ds/quickstart` shows a linked list that never touches the heap.

Features
========

- **No heap required.** Pass :c:macro:`RCSW_NOALLOC_HANDLE`,
  :c:macro:`RCSW_NOALLOC_DATA` and/or :c:macro:`RCSW_NOALLOC_META` to supply
  memory yourself, or build with :cmake:variable:`RCSW_CONFIG_NOALLOC` to
  forbid allocation library-wide. Sizing functions (``xx_element_space()``,
  ``xx_meta_space()``) tell you how much to reserve. A few parts always need a
  heap; :cmake:variable:`RCSW_CONFIG_NOALLOC` lists them. See
  :ref:`concepts/memory-model`.

- **Bare metal and POSIX from one codebase.** The core, data structures,
  algorithms, utilities, logging, and a ``printf()`` replacement work without
  an OS; threading, process management, and the software bus are added on
  POSIX. See :ref:`platforms`.

- **Alignment handled for you.** Caller buffers are declared as ``dptr_t``
  arrays, aligned to :c:macro:`RCSW_CONFIG_PTR_ALIGN` for the target, so stored
  structs don't fault on cores that trap on misaligned access. See
  :ref:`concepts/memory-model`.

- **Configurable argument checking.** Public functions validate their
  arguments with precondition checks that, chosen at build time, return an
  error with ``errno = EINVAL``, ``assert()``, or compile out entirely. See
  :ref:`concepts/error-handling/fpc`.

- **Pluggable logging.** One set of macros (:c:macro:`ER_DEBUG`,
  :c:macro:`ER_WARN`, ...) with per-module control, compile-time level
  filtering that removes disabled statements entirely, and a choice of
  backend: the built-in LOG4CL or simple plugins,
  `zlog <https://github.com/HardySimpson/zlog>`_, or your own. See
  :ref:`concepts/event-reporting` and :ref:`library/er`.

- **Tested.** Every module has unit tests (Catch2), run in CI under
  AddressSanitizer, with coverage tracked. The tests double as usage examples.

.. _platforms:

Components
==========

RCSW is split into components, roughly one per directory under
``include/rcsw``. Which ones are built depends on
:cmake:variable:`RCSW_BUILD_FOR`; how they depend on each other is covered in
:ref:`concepts/components`.

.. list-table::
   :header-rows: 1
   :widths: 16 54 15 15

   * - Component
     - Contents
     - ``POSIX``
     - ``BAREMETAL``

   * - :ref:`library/ds`
     - Ringbuffer, FIFO, multi-FIFO, lock-free single-producer/consumer raw
       FIFO, linked list, dynamic array, hashmap, binary heap, binary search
       tree (plain, red-black, order-statistic, interval), static/dynamic/
       adjacency matrices, iterators.
     - ✓
     - ✓

   * - :ref:`library/algorithm`
     - Binary search, quicksort, insertion sort, radix sort, edit distance,
       longest common subsequence, matrix-chain ordering.
     - ✓
     - ✓

   * - :ref:`library/utils`
     - Checksums (XOR, additive, CRC-32), hashes (FNV-1a, Jenkins, DJB2),
       bit and byte manipulation, register/memory access and hex dumps,
       ``timespec`` arithmetic.
     - ✓
     - ✓ (except time utilities)

   * - :ref:`library/stdio`
     - ``printf()`` family, string and memory routines, number conversions:
       enough to print from a bootloader with no libc.
     - ✓ (optional; disable with :cmake:variable:`RCSW_CONFIG_NO_STDIO`)
     - ✓ (primary use case)

   * - :ref:`library/er`
     - Event reporting (logging) front end and plugins.
     - ✓ (all plugins)
     - ✓ (``simple`` plugin only without libc)

   * - :ref:`library/multithread`
     - Mutex, condition variable, binary and counting semaphores, fair
       reader/writer lock, reference-counted memory pool, producer-consumer
       queue, thread-to-core pinning.
     - ✓
     - ✗ (requires POSIX threads)

   * - :ref:`library/multiprocess`
     - ``fork()``/``exec()`` helper, socket (CPU package) pinning.
     - ✓ (socket pinning: Linux only)
     - ✗

   * - :ref:`library/swbus`
     - Publish-subscribe software bus with zero-copy publishing.
     - ✓
     - ✗ (requires multithread)

   * - :ref:`library/console`
     - Minimon, an interactive serial monitor for board bring-up: read and
       write memory, load and send data, jump, plus your own commands.
     - Built for testing only
     - ✓ (intended target)

   * - :ref:`api/tool`
     - Grind, lightweight timing and execution-count instrumentation.
     - ✓
     - ✗ (requires POSIX)

   * - :ref:`api/version`
     - Build provenance, version, and license information.
     - ✓
     - ✓

:ref:`api/core` and :ref:`api/al` (status codes, allocation, flags, compiler
helpers, and the platform abstraction layer) underlie every component and are
documented in the API reference only.

Documentation
=============

.. list-table::
   :widths: 25 75

   * - :ref:`startup`
     - Linking RCSW into your project, building it, and every build option.

   * - :ref:`concepts`
     - The memory model, error handling, components and linking, event
       reporting, data structure conventions, and concurrency. Read these
       first; the rest of the documentation assumes them.

   * - :ref:`library`
     - A guide to each component: what it's for, how to use it, and its
       caveats.

   * - :ref:`api`
     - Generated from the headers.

.. toctree::
   :hidden:
   :maxdepth: 2

   src/startup.rst
   src/concepts/index.rst
   src/library/index.rst
   src/api/index.rst
