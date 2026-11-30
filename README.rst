.. SPDX-License-Identifier: MIT

==========================
Reusable C Software (RCSW)
==========================

.. |ci-master| image:: https://github.com/jharwell/rcsw/actions/workflows/ci.yml/badge.svg?branch=master
.. |ci-devel| image:: https://github.com/jharwell/rcsw/actions/workflows/ci.yml/badge.svg?branch=devel
.. |coverage-master| image:: https://coveralls.io/repos/github/jharwell/rcsw/badge.svg?branch=master
                             :target: https://coveralls.io/github/jharwell/rcsw?branch=master
.. |coverage-devel| image:: https://coveralls.io/repos/github/jharwell/rcsw/badge.svg?branch=devel
                            :target: https://coveralls.io/github/jharwell/rcsw?branch=devel
.. |license| image:: https://img.shields.io/github/license/jharwell/rcsw
                     :target: https://github.com/jharwell/rcsw/blob/master/LICENSE
.. |maintenance| image:: https://img.shields.io/badge/Maintained%3F-yes-green.svg

.. |standard| image:: https://img.shields.io/badge/C-11%20(gnu11)-blue?logo=c

:Release: |ci-master| |coverage-master|
:Development: |ci-devel| |coverage-devel|
:Requires: |standard| |license|
:Misc: |maintenance|

RCSW is a C library of building blocks (data structures, algorithms,
synchronization, logging, and the small runtime pieces an embedded project
ends up writing for itself) that runs everywhere from a bare-metal bootloader
with no heap and no libc to a multithreaded Linux application.

Its defining feature is that **you decide where the memory comes from.** Every
module that owns memory can take its handle, its element storage, and its
bookkeeping from the caller instead of ``malloc()``, independently. The same
linked list, hashmap, or memory pool code works with a heap on Linux and
entirely from static buffers on a microcontroller.

**Documentation:** https://jharwell.github.io/rcsw — features, the full
component list and platform support, concepts, build options, and the API
reference.

Quick Start
===========

From a CMake project, via `CPM <https://github.com/cpm-cmake/CPM.cmake>`_:

.. code-block:: cmake

   CPMAddPackage(
     NAME rcsw
     GITHUB_REPOSITORY jharwell/rcsw
     VERSION <version>
   )
   target_link_libraries(myapp PRIVATE rcsw::rcsw)

`Using RCSW <https://jharwell.github.io/rcsw/src/startup.html>`_ covers
``find_package()``, component builds, building from a clone, and every build
option. For a heap-free example, see the
`data structures quickstart <https://jharwell.github.io/rcsw/src/library/ds.html#quickstart-example>`_.

License
=======

MIT. See `LICENSE <LICENSE>`_.
