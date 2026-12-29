/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_SDK_H
#define KORE_SDK_H

/* Source kit version. See docs/releases.md for runtime compatibility. */
#define KORE_SDK_VERSION_MAJOR 0
#define KORE_SDK_VERSION_MINOR 1
#define KORE_SDK_VERSION_PATCH 0

#define KORE_SDK_STRINGIFY_PART_(x) #x
#define KORE_SDK_STRINGIFY_(x) KORE_SDK_STRINGIFY_PART_(x)
#define KORE_SDK_VERSION_STRING \
    KORE_SDK_STRINGIFY_(KORE_SDK_VERSION_MAJOR) "." \
    KORE_SDK_STRINGIFY_(KORE_SDK_VERSION_MINOR) "." \
    KORE_SDK_STRINGIFY_(KORE_SDK_VERSION_PATCH)

#endif
