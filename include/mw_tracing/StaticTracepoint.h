/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

// #if MW_HAVE_ELF &&
#if (defined(__x86_64__) || defined(__i386__) || defined(__aarch64__) || \
     defined(__arm__)) &&                                                \
    (!defined(MW_DISABLE_SDT) || !MW_DISABLE_SDT)

#define MW_HAVE_SDT 1

#include "mw_tracing/StaticTracepoint-ELF.h"

#define MW_SDT(provider, name, ...)                                \
  MW_SDT_PROBE_N(provider, name, 0, MW_SDT_NARG(0, ##__VA_ARGS__), \
                 ##__VA_ARGS__)
// Use MW_SDT_DEFINE_SEMAPHORE(provider, name) to define the semaphore
// as global variable before using the MW_SDT_WITH_SEMAPHORE macro
#define MW_SDT_WITH_SEMAPHORE(provider, name, ...)                 \
  MW_SDT_PROBE_N(provider, name, 1, MW_SDT_NARG(0, ##__VA_ARGS__), \
                 ##__VA_ARGS__)
#define MW_SDT_IS_ENABLED(provider, name) (MW_SDT_SEMAPHORE(provider, name) > 0)

#else

#define MW_HAVE_SDT 0

#define MW_SDT(provider, name, ...)     \
  do {                                  \
    [](auto const&...) {}(__VA_ARGS__); \
  } while (0)
#define MW_SDT_WITH_SEMAPHORE(provider, name, ...) \
  do {                                             \
    [](auto const&...) {}(__VA_ARGS__);            \
  } while (0)
#define MW_SDT_IS_ENABLED(provider, name) (false)
#define MW_SDT_SEMAPHORE(provider, name) mw_sdt_semaphore_##provider##_##name
#define MW_SDT_DEFINE_SEMAPHORE(provider, name)    \
  extern "C" {                                     \
  unsigned short MW_SDT_SEMAPHORE(provider, name); \
  }
#define MW_SDT_DECLARE_SEMAPHORE(provider, name) \
  extern "C" unsigned short MW_SDT_SEMAPHORE(provider, name)

#endif
