# Download the bundled Lucide icon library into assets/lucide/.
#
# Run as a standalone CMake script:
#     cmake -P scripts/fetch_icons.cmake             # fetch if missing
#     cmake -DFORCE=ON -P scripts/fetch_icons.cmake  # always re-download
#
# The Lucide icon set (~2,000 SVGs, ~4 MB) is NOT checked into git — it is
# fetched on demand from the npm registry instead. resources.qrc compiles a
# handful of these icons into the binary via Qt AUTORCC, so the library MUST be
# present *before* the project is configured/built.
#
# This uses only CMake built-ins (file(DOWNLOAD) for HTTPS, file(ARCHIVE_EXTRACT)
# for the .tgz), so it adds no toolchain dependency beyond CMake, which the build
# already requires. It is invoked automatically by the Makefile.
#
# What it does:
#   1. If the library already looks present (stamp exists + icons/ non-empty),
#      do nothing — safe to run repeatedly.
#   2. Otherwise download lucide-static@<LUCIDE_VERSION> from npm and copy out
#      just the subset the repo uses:
#          icons/  tags.json  icon-nodes.json  LICENSE  package.json
#      package.json is written as lucide-package.json so it cannot be mistaken
#      for an app manifest.
#   3. Touch a stamp file (.lucide.stamp at the repo root) so the Makefile — and
#      this script — can tell the fetch already ran. The stamp is written LAST,
#      so it only exists once the fetch fully succeeded.

cmake_minimum_required(VERSION 3.18)  # file(ARCHIVE_EXTRACT)

# Pin the version so builds are reproducible. Keep this in sync with the
# "Version" line in assets/README.md and assets/lucide/lucide-package.json.
set(LUCIDE_VERSION "1.20.0")
set(TARBALL_URL
    "https://registry.npmjs.org/lucide-static/-/lucide-static-${LUCIDE_VERSION}.tgz")

# Repo layout: this file lives in <root>/scripts/, the library goes in
# <root>/assets/lucide/, and the fetch stamp sits at <root>/.lucide.stamp.
get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(DEST "${ROOT}/assets/lucide")
set(STAMP "${ROOT}/.lucide.stamp")
set(TMP "${ROOT}/.lucide-tmp")  # scratch dir, removed on success (git-ignored)

# 1. Skip if already fetched (unless -DFORCE=ON).
file(GLOB _existing_icons "${DEST}/icons/*.svg")
if(NOT FORCE AND EXISTS "${STAMP}" AND _existing_icons)
  message(STATUS "Lucide icons already present in ${DEST} (stamp: .lucide.stamp)")
  return()
endif()

# 2. Download the npm tarball into a scratch dir.
file(REMOVE_RECURSE "${TMP}")
file(MAKE_DIRECTORY "${TMP}")
set(_tarball "${TMP}/lucide.tgz")

message(STATUS "Downloading lucide-static@${LUCIDE_VERSION} from ${TARBALL_URL}")
file(DOWNLOAD "${TARBALL_URL}" "${_tarball}" STATUS _dl TLS_VERIFY ON)
list(GET _dl 0 _dl_code)
if(NOT _dl_code EQUAL 0)
  list(GET _dl 1 _dl_msg)
  file(REMOVE_RECURSE "${TMP}")
  message(FATAL_ERROR "Failed to download Lucide icons: ${_dl_msg}")
endif()

# 3. Extract. Everything in the tarball is rooted under "package/".
file(ARCHIVE_EXTRACT INPUT "${_tarball}" DESTINATION "${TMP}/extracted")
set(_pkg "${TMP}/extracted/package")

# 4. Copy out just the subset we keep, replacing any previous contents so a
#    re-fetch can't leave stale files behind.
file(REMOVE_RECURSE "${DEST}")
file(MAKE_DIRECTORY "${DEST}")
file(COPY "${_pkg}/icons" DESTINATION "${DEST}")  # -> ${DEST}/icons/*.svg
file(COPY
       "${_pkg}/tags.json"
       "${_pkg}/icon-nodes.json"
       "${_pkg}/LICENSE"
     DESTINATION "${DEST}")
file(COPY "${_pkg}/package.json" DESTINATION "${DEST}")
file(RENAME "${DEST}/package.json" "${DEST}/lucide-package.json")

# 5. Sanity-check that we actually got icons (guards against an upstream layout
#    change silently producing an empty library).
file(GLOB _icons "${DEST}/icons/*.svg")
list(LENGTH _icons _n)
if(_n EQUAL 0)
  file(REMOVE_RECURSE "${TMP}")
  message(FATAL_ERROR "No icons were extracted — tarball layout may have changed")
endif()
message(STATUS "Extracted ${_n} icons into ${DEST}/icons")

# 6. Clean up scratch, then touch the stamp last to mark success.
file(REMOVE_RECURSE "${TMP}")
file(WRITE "${STAMP}" "lucide-static@${LUCIDE_VERSION}\n")
message(STATUS "Done. Wrote stamp ${STAMP}")
